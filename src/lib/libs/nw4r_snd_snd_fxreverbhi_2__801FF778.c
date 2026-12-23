/* lib/libs/nw4r_snd_snd_fxreverbhi_2__801FF778.c: nw4r_snd_FxReverbHi_GetRequiredMemSize. Belongs to lib/libs/nw4r_snd_snd_fxreverbhi_2.c, kept apart because its declarations differ from its neighbours'. */
/* 801FF778 size 0x2C likely: vtable 802A2F20 slot order, AXFXReverbHi calls */
#include "wb/libs.h"

s32 AXFXReverbHiExpGetMemSize(void *arg0);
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
