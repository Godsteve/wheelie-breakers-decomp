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
