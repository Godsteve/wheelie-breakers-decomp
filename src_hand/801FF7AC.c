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
