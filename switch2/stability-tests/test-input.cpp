#include <cassert>
#include <chrono>
#include <algorithm>
#include <cstdint>
#include <cstdio>
using u64=uint64_t;
constexpr u64 KEY_UP=1, KEY_DOWN=2, KEY_LEFT=4, KEY_RIGHT=8;
u64 input(u64 keysDown,u64 keysHeld,bool handled=false,bool touchDetected=false){
const u64 tapMask = KEY_UP | KEY_DOWN | KEY_LEFT | KEY_RIGHT;
            const u64 tap = keysDown & tapMask;
            if (!handled && !touchDetected && !keysHeld && tap && !(keysDown & ~tapMask) &&
                ((!!(tap & KEY_UP)) + (!!(tap & KEY_DOWN)) +
                 (!!(tap & KEY_LEFT)) + (!!(tap & KEY_RIGHT)) == 1))
                keysHeld = tap;
return keysHeld;
}
struct SwitifyIpcBrowseItem {unsigned generation;};
struct List {void addItem(void*){}};
struct Clock {static int now(){return ticks++;} static inline int ticks=0;};
#define R_FAILED(x) (x)
int fail=0, seen=0;
bool switifyIpcGetBrowseItem(unsigned i,SwitifyIpcBrowseItem* item){
assert(i==seen);item->generation=1;return fail>0 && fail--;}
struct Page {
struct {unsigned item_count=50,generation=1;} header;
List *pendingList=nullptr;
unsigned nextRow=0, failedReads=0,nextRefresh=0;
void read(List* list){
    const uint32_t count = std::min<uint32_t>(header.item_count, 128);
    pendingList = list;
    const auto deadline = std::chrono::steady_clock::now() + std::chrono::milliseconds(2);
    const auto first = nextRow;
    for (uint32_t index = first; index < count && index < first + 5; ++index) {
      if (index != first && std::chrono::steady_clock::now() >= deadline) return;
      SwitifyIpcBrowseItem item{};
      if (R_FAILED(switifyIpcGetBrowseItem(index, &item)) ||
          item.generation != header.generation) {
        nextRefresh = {};
        if (++failedReads >= 3) {
          pendingList = nullptr;
          list->addItem(nullptr);
        }
        return;
      }
      failedReads = 0;

      ++seen;
      nextRow = index + 1;
    }
    if (nextRow == count) pendingList = nullptr;
  }


};
int main(){
for(u64 k:{1,2,4,8}){
assert(input(k,0)==k && input(k,k)==k && input(k,0,true)==0 && input(k,0,false,true)==0);}
assert(!input(3,0)&&!input(16,0)&&!input(17,0)&&!input(0,0));
Page p; List l;fail=2;
int n=0;
do {int start=seen;p.read(&l);assert(seen-start<=5);assert(++n<100);}while(p.pendingList);
assert(seen==50);
seen=0;fail=4;Page q;for(int i=0;i<3;++i)q.read(&l);assert(!q.pendingList && !seen);
puts("PASS: released taps, holds, combinations, touch, 50 ordered rows, retry and abort");
}