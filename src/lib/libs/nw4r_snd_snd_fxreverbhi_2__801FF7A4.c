/* lib/libs/nw4r_snd_snd_fxreverbhi_2__801FF7A4.c: nw4r_snd_FxReverbHi_AssignWorkBuffer. Belongs to lib/libs/nw4r_snd_snd_fxreverbhi_2.c, kept apart because its declarations differ from its neighbours'. */
/* 801FF7A4 size 0x8 likely: vtable 802A2F20 slot order, AXFXReverbHi calls */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Gives the reverb effect its working memory. Returns false when it cannot be used. */
extern "C" bool nw4r_snd_FxReverbHi_AssignWorkBuffer(FxReverbHi* self, void* buffer, u32 size) {
    return self->mImpl.CreateHeap(buffer, size);
}
