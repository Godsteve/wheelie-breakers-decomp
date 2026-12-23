/* lib/libs/nw4r_snd_snd_fxreverbhi_2__801FF7AC.c: nw4r_snd_FxReverbHi_ReleaseWorkBuffer. Belongs to lib/libs/nw4r_snd_snd_fxreverbhi_2.c, kept apart because its declarations differ from its neighbours'. */
/* 801FF7AC size 0x8 likely: vtable 802A2F20 slot order, AXFXReverbHi calls */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Takes the working memory away from the reverb effect. */
extern "C" void nw4r_snd_FxReverbHi_ReleaseWorkBuffer(FxReverbHi* self) {
    self->mImpl.DestroyHeap();
}
