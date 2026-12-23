/* lib/libs/nw4r_snd_snd_soundarchiveplayer_2__802093C0.c: nw4r_snd_SoundArchivePlayer_CreatePlayerHeap. Belongs to lib/libs/nw4r_snd_snd_soundarchiveplayer_2.c, kept apart because its declarations differ from its neighbours'. */
/* 802093C0 size 0xCC likely: vtable 802A3340, object order */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Creates a heap of heapSize bytes for one sound at *buffer and moves *buffer on behind it. Returns NULL when
 * there is no room before end. */
extern "C" PlayerHeap* nw4r_snd_SoundArchivePlayer_CreatePlayerHeap(SoundArchivePlayer* self, void** buffer, void* end, u32 heapSize) {
    void* heapBuffer = *buffer;
    void* heapEnd = ut::GetBlockEnd(heapBuffer, sizeof(PlayerHeap));
    if (ut::ComparePtr(heapEnd, end) > 0) {
        return NULL;
    }
    *buffer = heapEnd;
    /* first the heap object, then its memory on a 32-byte border */
    PlayerHeap* heap = new (heapBuffer) PlayerHeap;

    *buffer = ut::RoundUp(*buffer, 32);
    void* start = *buffer;
    void* dataEnd = ut::GetBlockEnd(start, heapSize);
    if (ut::ComparePtr(dataEnd, end) > 0) {
        return NULL;
    }
    *buffer = dataEnd;
    if (!heap->Create(start, heapSize)) {
        return NULL;
    }
    return heap;
}
