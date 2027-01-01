#include "background_backend.hpp"
#include <kaihen/plugin.h>
Handle pluginControl, pluginReady;
#include "switify_service.hpp"

#include "NXConsoleLog.h"


#include <switch.h>

#include <sys/stat.h>
#include <unistd.h>

#include <cstdio>
#include <ctime>
extern "C" void __libnx_init_time(void);
#include <memory>
#include <new>

namespace {

constexpr SocketInitConfig SocketConfig = {
    .tcp_tx_buf_size = 0x800,
    .tcp_rx_buf_size = 0x1000,
    .tcp_tx_buf_max_size = 0x2EE0,
    .tcp_rx_buf_max_size = 0x4000,
    .udp_tx_buf_size = 0x2000,
    .udp_rx_buf_size = 0xA500,
    .sb_efficiency = 2,
    .num_bsd_sessions = 3,
    .bsd_service_type = BsdServiceType_System,
};

Result socketInitResult = MAKERESULT(Module_Libnx, LibnxError_NotInitialized);

void abortUnless(Result result) {
  if (R_FAILED(result)) diagAbortWithResult(result);
}

}  // namespace

extern "C" {

uint32_t __nx_applet_type = AppletType_None;
uint32_t __nx_fs_num_sessions = 2;

size_t __nx_heap_size = 0x800000;
void __appInit(void) {}
void __appExit(void) {}
}
static int run(void*) {
  abortUnless(pluginRuntimeInitializeWithService(&pluginReady,&pluginControl));
  // Plugin bootstrap replaces __appInit. Set up libc wall time before
  // starting any network workers so TLS checks use the console clock.
  const Result clockResult = timeInitialize();
  if (R_SUCCEEDED(clockResult)) __libnx_init_time();
  const std::time_t now = std::time(nullptr);
  const bool clockReady = R_SUCCEEDED(clockResult) && now >= 1735689600LL;
  abortUnless(fsInitialize());
  abortUnless(fsdevMountSdmc());
  mkdir("/config", 0755);
  mkdir("/config/Switify", 0755);
  nxlog::installBellLogger();
  nxlog::setLogFile("/config/Switify/background.log", 512 * 1024);
  nxlog::setQueueEnabled(false);
  nxlog::pushf("Switify v1.0.1 clock rc=0x%08X unix=%lld", clockResult,
               static_cast<long long>(now));
#ifdef SWITIFY_LIGHTWEIGHT_OVERLAY
  nxlog::push(
      "Switify Phase 2 background engine 0.5.0-lite1 starting");
#else
  nxlog::push("Switify Phase 2 background engine 0.6.0 starting");
#endif
#ifdef SWITIFY_LIGHTWEIGHT_OVERLAY
  nxlog::push("Optimized profile: 3072 KiB heap, Vorbis-only decoder");
#else
  nxlog::push("Resilient profile: 8192 KiB heap, Vorbis-only decoder");
#endif
  nxlog::push(
      "Network profile: bsd:s only, 3 sessions, 160 KiB transfer, no overlay sockets");
  nxlog::push("Network profile: TCP and UDP pairing");
  nxlog::pushHeapUsage("startup");

  // ServiceCore owns the fixed-capacity browsing snapshot and is far larger
  // than the 16 KiB main-thread stack. Keep all long-lived engine state on the
  // process heap so adding browse fields cannot silently overflow that stack.
  auto core = std::unique_ptr<switify::phase2::ServiceCore>(
      new (std::nothrow) switify::phase2::ServiceCore());
  if (!core)
    diagAbortWithResult(MAKERESULT(Module_Libnx, LibnxError_OutOfMemory));
  nxlog::pushHeapUsage("service core ready");
  abortUnless(switify::phase2::switch_service::initialize(*core));

  abortUnless(svcSignalEvent(pluginReady));
  // A failed bsd:u initialization coincided with a console crash. Do not
  // retry it, even if the system service is unavailable on this firmware.
  if (clockReady) {
    nxlog::pushf("Switify: opening bsd:s app=%u", pluginRunningApplication() ? 1u : 0u);
    socketInitResult = socketInitialize(&SocketConfig);
    nxlog::pushf("Switify: bsd:s initialization rc=0x%08X", socketInitResult);
  }
  auto backend = std::unique_ptr<switify::phase2::BackgroundBackend>(
      new (std::nothrow) switify::phase2::BackgroundBackend(*core));
  if (!backend)
    diagAbortWithResult(MAKERESULT(Module_Libnx, LibnxError_OutOfMemory));
  bool backendStarted = false;
  if (!clockReady) {
    char detail[40];
    if (R_FAILED(clockResult))
      std::snprintf(detail,sizeof(detail),"Clock service 0x%08X",clockResult);
    else
      std::snprintf(detail,sizeof(detail),"Check console date and restart");
    core->configureCommands(false, SwitifyIpcCapability_Status, 0);
    core->publishTrack({}, {}, detail, 0);
    core->publishServiceState(SwitifyServiceState_Error, 0);
  } else if (R_SUCCEEDED(socketInitResult)) {
    backendStarted = backend->start();
    if (!backendStarted) diagAbortWithResult(MAKERESULT(421, 10));
    nxlog::pushHeapUsage("Spotify backend started");
  } else {
    char detail[40];
    std::snprintf(detail, sizeof(detail), "bsd:s unavailable 0x%08X",
                  socketInitResult);
    core->configureCommands(false, SwitifyIpcCapability_Status, 0);
    core->publishServiceState(SwitifyServiceState_Error, 0);
    core->publishTrack({}, {}, detail, 0);
    nxlog::pushf("Socket initialization failed: 0x%08X", socketInitResult);
  }


  switify::phase2::switch_service::loop();

  abortUnless(switify::phase2::switch_service::exit());
  if (backendStarted) backend->stop();
  backend.reset();
  core.reset();

  if (R_SUCCEEDED(socketInitResult)) socketExit();
  fsdevUnmountDevice("sdmc");
  fsExit();
  if (R_SUCCEEDED(clockResult)) timeExit();
  pluginRuntimeExit();
  return 0;
}
int main() { return pluginRunWithStack(run,nullptr,0x40000); }

