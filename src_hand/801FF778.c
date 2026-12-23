/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Returns the memory needed by this reverb effect, rounded up to 32 bytes. */
extern "C" u32 nw4r_snd_FxReverbHi_GetRequiredMemSize(FxReverbHi* self) {
    return (AXFXReverbHiExpGetMemSize(&self->mAxfxParam) + AxfxImpl::HEAP_SIZE_MIN + 31) & ~31;
}
