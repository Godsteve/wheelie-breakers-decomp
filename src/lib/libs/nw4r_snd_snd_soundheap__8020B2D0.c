/* lib/libs/nw4r_snd_snd_soundheap__8020B2D0.c: nw4r_snd_SoundHeap_Create. Belongs to lib/libs/nw4r_snd_snd_soundheap.c, kept apart because its declarations differ from its neighbours'. */
/* 8020B2D0 size 0x8 likely: vtable 802A3390, mutex around FrameHeap */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Creates the sound heap in the given memory. */
extern "C" bool nw4r_snd_SoundHeap_Create(SoundHeap* self, void* base, u32 size) {
    return self->mFrameHeap.Create(base, size);
}
