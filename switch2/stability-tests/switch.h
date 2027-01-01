#pragma once
#include <cstdlib>
#include <cstdint>
#include <cassert>
#include <deque>
#include <set>
#include <cstring>
#include <malloc.h>
using Result=unsigned;
using u32=unsigned;
#define R_FAILED(x) ((x)!=0)
struct AudioOutBuffer {AudioOutBuffer* next;void* buffer;size_t buffer_size,data_size,data_offset;};
inline int fault=0, starts=0, exits=0, waits=0, sleeps=0, allocs=0, failAt=-1;
inline std::deque<AudioOutBuffer*> q;
inline std::set<void*> live;
inline void* testAlloc(size_t a,size_t n){
 if(allocs++==failAt)return nullptr;
 auto p=_aligned_malloc(n,a);assert(p && live.insert(p).second);return p;
}
inline void testFree(void* p){if(p){assert(live.erase(p)==1);_aligned_free(p);}}
inline Result audoutInitialize(){++starts;return fault==1;}
inline Result audoutStartAudioOut(){return fault==2;}
inline void audoutStopAudioOut(){}
inline void audoutExit(){++exits;q.clear();}
inline void svcSleepThread(long long ns){assert(ns==20000000);++sleeps;}
inline Result audoutAppendAudioOutBuffer(AudioOutBuffer* b){
 if(fault==3)return 1;
 for(auto p:q)assert(p!=b);
 assert(q.size()<4);q.push_back(b);return 0;
}
inline Result audoutWaitPlayFinish(AudioOutBuffer** b,u32* n,uint64_t ns){
 assert(ns==500000000 && !q.empty());++waits;
 if(fault==4)return 1;
 if(fault==5)return 0;
 *n=1;*b=q.front();if(fault==6){*b=q.back();return 0;}
 q.pop_front();return 0;
}
