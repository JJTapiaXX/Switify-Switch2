#include "artwork_loader.hpp"

#ifdef SWITIFY_LIGHTWEIGHT_OVERLAY

namespace switify::artwork {

// The compatibility build keeps the player's existing music-note placeholder
// and never claims the artwork BSD session, worker thread, JPEG buffers, or
// cache files.  Playback and browsing are owned by the separate service.
bool initialize() { return true; }
void shutdown() {}
void request(const std::string&, int) {}
void borrow(const uint8_t** pixels, int* width, int* height) {
  if (pixels) *pixels = nullptr;
  if (width) *width = 0;
  if (height) *height = 0;
}

}  // namespace switify::artwork

#else


#include <switch.h>
#define STBI_ONLY_JPEG
#define STBI_NO_STDIO
#define STBI_MAX_DIMENSIONS 1024
#define STB_IMAGE_STATIC
#define STB_IMAGE_IMPLEMENTATION
#include "../../../vendor/borealis/library/include/borealis/extern/nanovg/stb_image.h"

#include <algorithm>
#include <atomic>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cctype>
#include <string>
#include <sys/stat.h>
#include <vector>

namespace switify::artwork {
namespace {

constexpr size_t MaxEncodedBytes = 384 * 1024;
constexpr size_t MaxCacheEntries = 128;
constexpr uint64_t RetryDelayNs = UINT64_C(1500000000);
constexpr const char* CacheDirectory =
    "sdmc:/config/Switify/artwork-cache";
constexpr const char* CacheIndex =
    "sdmc:/config/Switify/artwork-cache/index";

std::atomic_bool running{false};
bool threadCreated = false;
Thread workerThread{};
Mutex stateMutex{};
CondVar stateChanged{};

std::string wantedUrl;
int wantedSize = 176;
std::string failedUrl;
uint64_t retryAt = 0;

uint8_t* shownPixels = nullptr;
int shownWidth = 0;
int shownHeight = 0;
std::string shownUrl;

uint8_t* pendingPixels = nullptr;
int pendingWidth = 0;
int pendingHeight = 0;
std::string pendingUrl;

std::string cacheKey(const std::string& url) {
  uint64_t hash = UINT64_C(14695981039346656037);
  for (const unsigned char byte : url) {
    hash ^= byte;
    hash *= UINT64_C(1099511628211);
  }
  char encoded[17]{};
  std::snprintf(encoded, sizeof(encoded), "%016llx",
                static_cast<unsigned long long>(hash));
  return encoded;
}

std::string cachePath(const std::string& url) {
  return std::string(CacheDirectory) + "/" + cacheKey(url) + ".img";
}

std::string cacheKeyPath(const std::string& key) {
  return std::string(CacheDirectory) + "/" + key + ".img";
}

bool validCacheKey(const std::string& key) {
  if (key.size() != 16) return false;
  return std::all_of(key.begin(), key.end(), [](unsigned char value) {
    return (value >= '0' && value <= '9') ||
           (value >= 'a' && value <= 'f');
  });
}

void touchCache(const std::string& url) {
  std::vector<std::string> order;
  FILE* input = std::fopen(CacheIndex, "r");
  if (input) {
    char line[64]{};
    while (std::fgets(line, sizeof(line), input)) {
      std::string key(line);
      while (!key.empty() && (key.back() == '\r' || key.back() == '\n'))
        key.pop_back();
      if (validCacheKey(key) &&
          std::find(order.begin(), order.end(), key) == order.end()) {
        order.push_back(std::move(key));
        if (order.size() > MaxCacheEntries) order.erase(order.begin());
      }
    }
    std::fclose(input);
  }

  const std::string key = cacheKey(url);
  const auto previous = std::find(order.begin(), order.end(), key);
  if (previous != order.end()) order.erase(previous);
  order.push_back(key);
  while (order.size() > MaxCacheEntries) {
    std::remove(cacheKeyPath(order.front()).c_str());
    order.erase(order.begin());
  }

  const std::string temporary = std::string(CacheIndex) + ".overlay.tmp";
  FILE* output = std::fopen(temporary.c_str(), "w");
  if (!output) return;
  bool written = true;
  for (const auto& item : order)
    if (std::fprintf(output, "%s\n", item.c_str()) < 0) written = false;
  const bool closed = std::fclose(output) == 0;
  if (!written || !closed) {
    std::remove(temporary.c_str());
    return;
  }
  std::remove(CacheIndex);
  if (std::rename(temporary.c_str(), CacheIndex) != 0)
    std::remove(temporary.c_str());
}

bool supportedJpeg(const std::vector<uint8_t>& bytes) {
  return bytes.size() >= 3 && bytes[0] == 0xFF && bytes[1] == 0xD8 &&
         bytes[2] == 0xFF;
}

std::vector<uint8_t> readFile(const std::string& path) {
  std::vector<uint8_t> bytes;
  FILE* file = std::fopen(path.c_str(), "rb");
  if (!file) return bytes;
  if (std::fseek(file, 0, SEEK_END) != 0) {
    std::fclose(file);
    return bytes;
  }
  const long length = std::ftell(file);
  if (length <= 0 || static_cast<size_t>(length) > MaxEncodedBytes + 64 ||
      std::fseek(file, 0, SEEK_SET) != 0) {
    std::fclose(file);
    return bytes;
  }
  bytes.resize(static_cast<size_t>(length));
  if (std::fread(bytes.data(), 1, bytes.size(), file) != bytes.size())
    bytes.clear();
  std::fclose(file);
  return bytes;
}

uint8_t* decodeJpeg(const std::vector<uint8_t>& bytes, int targetSize,
                    int* width, int* height) {
  *width = 0;
  *height = 0;
  if (!supportedJpeg(bytes)) return nullptr;

  int w=0,h=0,n=0;
  if (targetSize < 1 || !stbi_info_from_memory(bytes.data(),bytes.size(),&w,&h,&n)
      || w<1 || h<1 || w>1024 || h>1024) return nullptr;
  auto* pixels=stbi_load_from_memory(bytes.data(),bytes.size(),&w,&h,&n,4);
  if (!pixels) return nullptr;
  const int extent=std::max({w,h,targetSize});
  *width=std::max(1,w*targetSize/extent);
  *height=std::max(1,h*targetSize/extent);
  // Shrinking in place is safe because the source never precedes the destination.
  for(int y=0;y<*height;y++) for(int x=0;x<*width;x++){
    int src=(y*h / *height)*w + x*w / *width;
    int dst=y * *width+x;
    if(src!=dst) std::memcpy(pixels+4*dst,pixels+4*src,4);
  }
  return pixels;
}

void worker(void*) {
  while (running.load()) {
    std::string job;
    int targetSize = 176;
    mutexLock(&stateMutex);
    while (running.load()) {
      const uint64_t now = armTicksToNs(armGetSystemTick());
      const bool alreadyAvailable =
          !wantedUrl.empty() &&
          (wantedUrl == shownUrl || wantedUrl == pendingUrl);
      const bool coolingDown =
          wantedUrl == failedUrl && now < retryAt;
      if (!wantedUrl.empty() && !alreadyAvailable && !coolingDown) break;
      if (coolingDown)
        condvarWaitTimeout(&stateChanged, &stateMutex, retryAt - now);
      else
        condvarWait(&stateChanged, &stateMutex);
    }
    if (!running.load()) {
      mutexUnlock(&stateMutex);
      return;
    }
    job = wantedUrl;
    targetSize = wantedSize;
    mutexUnlock(&stateMutex);

    std::vector<uint8_t> encoded = readFile(cachePath(job));
    int width = 0;
    int height = 0;
    uint8_t* decoded = decodeJpeg(encoded, targetSize, &width, &height);
    if (decoded) touchCache(job);
    if (!decoded && job.size()==64 && std::isxdigit(static_cast<unsigned char>(job.back()))) {
      encoded = readFile("sdmc:/config/Switify/cover-" + job.substr(63) + ".bin");
      if (encoded.size()>job.size() && !std::memcmp(encoded.data(),job.data(),job.size())) {
        encoded.erase(encoded.begin(),encoded.begin()+job.size());
        decoded = decodeJpeg(encoded,targetSize,&width,&height);
      }
    }
    // The compressed response/cache buffer is transient. Release its capacity
    // before publishing the RGBA image so only the drawable cover remains.
    std::vector<uint8_t>().swap(encoded);

    mutexLock(&stateMutex);
    if (job == wantedUrl && decoded) {
      std::free(pendingPixels);
      pendingPixels = decoded;
      pendingWidth = width;
      pendingHeight = height;
      pendingUrl = job;
      failedUrl.clear();
      retryAt = 0;
    } else {
      std::free(decoded);
      if (job == wantedUrl) {
        failedUrl = job;
        retryAt = armTicksToNs(armGetSystemTick()) + RetryDelayNs;
      }
    }
    mutexUnlock(&stateMutex);
  }
}

}  // namespace

bool initialize() {
  if (threadCreated) return true;
  mutexInit(&stateMutex);
  condvarInit(&stateChanged);
  running = true;
  Result result = threadCreate(&workerThread, worker, nullptr, nullptr, 0x20000,
                               0x3B, -2);
  const bool created = R_SUCCEEDED(result);
  if (R_SUCCEEDED(result)) result = threadStart(&workerThread);
  if (R_FAILED(result)) {
    running = false;
    if (created) threadClose(&workerThread);
    return false;
  }
  threadCreated = true;
  return true;
}

void shutdown() {
  if (!threadCreated) return;
  running = false;
  mutexLock(&stateMutex);
  condvarWakeAll(&stateChanged);
  mutexUnlock(&stateMutex);
  threadWaitForExit(&workerThread);
  threadClose(&workerThread);
  threadCreated = false;
  std::free(shownPixels);
  std::free(pendingPixels);
  shownPixels = nullptr;
  pendingPixels = nullptr;
  shownUrl.clear();
  pendingUrl.clear();
  wantedUrl.clear();
}

void request(const std::string& url, int targetSize) {
  if (url.empty()) return;
  if (!threadCreated && !initialize()) return;
  mutexLock(&stateMutex);
  const bool changed = wantedUrl != url;
  wantedUrl = url;
  wantedSize = std::clamp(targetSize, 64, 256);
  if (changed) {
    failedUrl.clear();
    retryAt = 0;
    condvarWakeAll(&stateChanged);
  }
  mutexUnlock(&stateMutex);
}

void borrow(const uint8_t** pixels, int* width, int* height) {
  if (pixels) *pixels = nullptr;
  if (width) *width = 0;
  if (height) *height = 0;
  if (!threadCreated) return;

  mutexLock(&stateMutex);
  if (!pendingUrl.empty() && pendingUrl == wantedUrl) {
    std::free(shownPixels);
    shownPixels = pendingPixels;
    shownWidth = pendingWidth;
    shownHeight = pendingHeight;
    shownUrl = pendingUrl;
    pendingPixels = nullptr;
    pendingWidth = 0;
    pendingHeight = 0;
    pendingUrl.clear();
  }
  if (!wantedUrl.empty() && shownUrl == wantedUrl) {
    if (pixels) *pixels = shownPixels;
    if (width) *width = shownWidth;
    if (height) *height = shownHeight;
  }
  mutexUnlock(&stateMutex);
}

}  // namespace switify::artwork

#endif  // SWITIFY_LIGHTWEIGHT_OVERLAY
