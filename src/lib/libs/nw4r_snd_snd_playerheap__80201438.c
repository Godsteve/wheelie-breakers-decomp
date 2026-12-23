/* lib/libs/nw4r_snd_snd_playerheap__80201438.c: __dt__Q44nw4r3snd6detail10PlayerHeapFv. Belongs to lib/libs/nw4r_snd_snd_playerheap.c, kept apart because its declarations differ from its neighbours'. */
/* 80201438 size 0xC4 likely: vtable 802A31A0, object order */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

extern "C" {
extern const void* const nw4r_snd_PlayerHeap_vtable[];
void Dispose__Q44nw4r3snd6detail22DisposeCallbackManagerFPvUlPv(DisposeCallbackManager* self, void* start, u32 size, void* arg);
void DisposeWave__Q44nw4r3snd6detail22DisposeCallbackManagerFPvUlPv(DisposeCallbackManager* self, void* start, u32 size, void* arg);
void __dl__FPv(void* object);
}
/* Gives all blocks back. Everybody who still plays sequence or wave data out of this heap is told first. */
inline void ClearHeap(PlayerHeap* heap) {
    SoundThreadLock lock;
    void* start = heap->firstByte_;
    Dispose__Q44nw4r3snd6detail22DisposeCallbackManagerFPvUlPv(&DisposeCallbackManager::GetInstance(), start, (u32)heap->blockAddress_ - (u32)start, NULL);
    start = heap->firstByte_;
    DisposeWave__Q44nw4r3snd6detail22DisposeCallbackManagerFPvUlPv(&DisposeCallbackManager::GetInstance(), start, (u32)heap->blockAddress_ - (u32)start, NULL);
    heap->blockAddress_ = heap->firstByte_;
    lock.Unlock();
}
/* Empties the heap and forgets its memory. inCharge > 0 means that the object itself is freed too. */
extern "C" PlayerHeap* __dt__Q44nw4r3snd6detail10PlayerHeapFv(PlayerHeap* self, short inCharge) {
    if (self != NULL) {
        SetVtable(self, nw4r_snd_PlayerHeap_vtable);
        ClearHeap(self);
        self->blockAddress_ = NULL;
        if (inCharge > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}
