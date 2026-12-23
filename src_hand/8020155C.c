/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

extern "C" {
void Dispose__Q44nw4r3snd6detail22DisposeCallbackManagerFPvUlPv(DisposeCallbackManager* self, void* start, u32 size, void* arg);
void DisposeWave__Q44nw4r3snd6detail22DisposeCallbackManagerFPvUlPv(DisposeCallbackManager* self, void* start, u32 size, void* arg);
}
/* Gives all blocks of the heap back at once. The sound thread is locked meanwhile, and everybody who still
 * plays sequence data or wave data out of this heap is told that the data goes away. */
extern "C" void Clear__Q44nw4r3snd6detail10PlayerHeapFv(PlayerHeap* self) {
    SoundThreadLock lock;
    void* start = self->firstByte_;
    Dispose__Q44nw4r3snd6detail22DisposeCallbackManagerFPvUlPv(&DisposeCallbackManager::GetInstance(), start, (u32)self->blockAddress_ - (u32)start, NULL);
    start = self->firstByte_;
    DisposeWave__Q44nw4r3snd6detail22DisposeCallbackManagerFPvUlPv(&DisposeCallbackManager::GetInstance(), start, (u32)self->blockAddress_ - (u32)start, NULL);
    self->blockAddress_ = self->firstByte_; /* the next block starts at the beginning again */
    lock.Unlock();
}
