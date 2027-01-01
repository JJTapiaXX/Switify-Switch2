#include <cassert>
#include <cstdint>
#include <cstdio>
#include <string>
using Result=unsigned;
using u64=uint64_t;
#define R_SUCCEEDED(r) ((r)==0)
#define R_FAILED(r) ((r)!=0)
#define MAKERESULT(a,b) (b)
int launches=0, calls=0;
bool app=false, fail=false;
u64 runningPid=0;

enum class ConnectionState { Starting, Dormant, Failed, Connected };
ConnectionState connectionState;
std::string serviceText, feedbackText, readyText;
int stops=0;
enum class PluginState { Unavailable, Closing, Stopped, Live };

PluginState state;
PluginState queryProcess(uint64_t* pid=nullptr){
 if(state==PluginState::Live && pid)*pid=42;
 return state;
}
void disconnectIpc(){}
namespace ult::module {
 bool start(const char*){++launches;if(!fail)state=PluginState::Live;return !fail;}
 bool stop(const char*){++stops;state=PluginState::Stopped;return true;}
}
std::string resultText(Result){return "failed";}
void refreshServiceState(bool updateFeedback = true) {
  uint64_t pid = 0;
  const auto state = queryProcess(&pid);
  if (state != PluginState::Live) {
    if (state != PluginState::Stopped) {
      disconnectIpc();
      runningPid = 0;
      connectionState = ConnectionState::Failed;
      serviceText = state == PluginState::Closing ? "Stopping" : "Plugin status unavailable";
      feedbackText = serviceText;
      return;
    }
    disconnectIpc();
    runningPid = 0;
    connectionState = ConnectionState::Dormant;
    serviceText = "Dormant";
    readyText = "Not started";
    if (updateFeedback) feedbackText = "Background service is not running";
    return;
  }


 runningPid=pid;connectionState=ConnectionState::Connected;
}
bool initialStartPending = true;
void launchService() {
  initialStartPending = false;
  refreshServiceState(false);
  if (runningPid != 0 || connectionState != ConnectionState::Dormant) return;

  Result result = ult::module::start("Switify") ? 0 : MAKERESULT(421, 11);
  uint64_t pid = 0;
  if (R_SUCCEEDED(result) && queryProcess(&pid) != PluginState::Live) result=MAKERESULT(421,13);
  if (R_FAILED(result) || pid == 0) {
    serviceText = "Launch failed";
    feedbackText = resultText(result);
    return;
  }

  runningPid = pid;
  connectionState = ConnectionState::Starting;
  serviceText = "Starting";
  feedbackText = "Starting Spotify in the background";
  readyText = "Waiting for readiness check";
}

void startOnce() {
  if (initialStartPending) launchService();
}

void stopService() {
  initialStartPending = false;
  disconnectIpc();
  const auto state = queryProcess();
  if (state == PluginState::Closing || state == PluginState::Unavailable) {
    feedbackText = state == PluginState::Closing ? "Already stopping" : "Plugin status unavailable";
    return;
  }
  if (state == PluginState::Stopped) {
    runningPid = 0;
    connectionState = ConnectionState::Dormant;
    serviceText = "Dormant";
    feedbackText = "Background playback is already stopped";
    return;
  }

  Result result = ult::module::stop("Switify") ? 0 : MAKERESULT(421, 12);
  if (R_FAILED(result)) {
    serviceText = "Stop failed";
    feedbackText = resultText(result);
    return;
  }

  runningPid = 0;
  connectionState = ConnectionState::Dormant;
  serviceText = "Dormant";
  feedbackText = "Background playback stopped";
}

namespace nxlog { void push(const char*){} void pushf(const char*,Result){} }
int pluginRunningApplication(){return app;}
enum { BsdServiceType_System=2 };
struct SocketInitConfig {
 unsigned tcp_tx_buf_size,tcp_rx_buf_size,tcp_tx_buf_max_size,tcp_rx_buf_max_size,udp_tx_buf_size,udp_rx_buf_size,sb_efficiency,num_bsd_sessions,bsd_service_type;
};
Result socketInitialize(const SocketInitConfig* cfg){
 ++calls;
 assert(cfg->bsd_service_type==2&&cfg->num_bsd_sessions==3);
 return fail?0xf601:0;
}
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


Result network(bool clockReady) {
 Result socketInitResult=999;
  if (clockReady) {
    nxlog::pushf("Switify: opening bsd:s app=%u", pluginRunningApplication() ? 1u : 0u);
    socketInitResult = socketInitialize(&SocketConfig);
    nxlog::pushf("Switify: bsd:s initialization rc=0x%08X", socketInitResult);
  }

 return socketInitResult;
}
int main(){
 for(int game=0;game<=1;++game){
   app=game;
   for(auto st:{PluginState::Stopped,PluginState::Live,PluginState::Closing,PluginState::Unavailable}){
     state=st;initialStartPending=true;launches=0;
     for(int i=0;i<30;i++)startOnce();
     assert(launches==(st==PluginState::Stopped));
   }
   state=PluginState::Stopped;initialStartPending=true;launches=0;fail=true;
   startOnce();startOnce();assert(launches==1);
   fail=false;launchService();assert(launches==2&&runningPid==42);
   launchService();assert(launches==2);
   stopService();startOnce();assert(launches==2&&runningPid==0);
   launchService();assert(launches==3&&runningPid==42);
   calls=0;assert(network(false)==999&&calls==0);
   assert(network(true)==0&&calls==1);
   fail=true;assert(network(true)==0xf601&&calls==2);fail=false;
 }
 puts("PASS: HOME and game startup, attach, unavailable, closing, failed start, stop and manual restart, system-only networking");
}
