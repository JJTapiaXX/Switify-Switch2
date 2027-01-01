#include "NXAudioSink.h"
#define __attribute__(x)
#include "NXConsoleLog.h"
#undef __attribute__
#include <algorithm>
#include <cmath>
#include <thread>
#include <cstdio>
#define aligned_alloc testAlloc
#define free testFree
#include "../../targets/switch/NXAudioSink.cpp"
#undef free
#undef aligned_alloc
namespace nxlog {
 void push(const std::string&){}
 void pushf(const char*,...){}
}
static int16_t frames[44100*2]{};
static void feed(NXAudioSink& s){s.feedPCMFrames((uint8_t*)frames,sizeof(frames));}
int main(){
 for(int i=0;i<4;i++){
   failAt=allocs+i;
   { NXAudioSink s;assert(!s.ok());feed(s); }
   assert(live.empty());
 }
 failAt=-1;
 for(int i=0;i<=6;i++){
   fault=i;waits=sleeps=exits=starts=0;
   {
     NXAudioSink s;assert(s.ok());feed(s);
     if(!fault){assert(waits>=5 && exits==0);s.flush();feed(s);}
     else{
       assert(q.empty() && exits==(i==1?0:1));
       if(i==6)assert(waits==4);
       feed(s);assert(starts==1 && sleeps==1);
       if(i==4){
         fault=0;std::this_thread::sleep_for(std::chrono::milliseconds(2050));
         feed(s);assert(starts==2 && waits>4);
       }
     }
   }
   assert(q.empty() && live.empty());
 }
 puts("PASS: normal playback, flush, allocation faults, init/start/append failures, timeout, empty/stalled releases, cooldown and recovery");
}

