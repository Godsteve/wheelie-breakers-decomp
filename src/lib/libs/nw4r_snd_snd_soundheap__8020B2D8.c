/* lib/libs/nw4r_snd_snd_soundheap__8020B2D8.c: nw4r_snd_SoundHeap_Destroy. Belongs to lib/libs/nw4r_snd_snd_soundheap.c, kept apart because its declarations differ from its neighbours'. */
/* 8020B2D8 size 0x8 likely: vtable 802A3390, mutex around FrameHeap */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Destroys the sound heap. */
extern "C" void nw4r_snd_SoundHeap_Destroy(SoundHeap* self) {
    self->mFrameHeap.Destroy();
}
