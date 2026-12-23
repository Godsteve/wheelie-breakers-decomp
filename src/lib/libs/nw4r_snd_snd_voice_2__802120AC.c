/* lib/libs/nw4r_snd_snd_voice_2__802120AC.c: nw4r_snd_Voice_SetLpfFreq. Belongs to lib/libs/nw4r_snd_snd_voice_2.c, kept apart because its declarations differ from its neighbours'. */
/* 802120AC size 0x44 guess: vtable 802A34BC, up to 4x2 AxVoices, dirty flags at +0xA2 */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r::snd;
using namespace nw4r::snd::detail;
using namespace nw4r;

/* Sets the low-pass filter, limited to 0 to 1. At 1 the sound is not changed. */
extern "C" void nw4r_snd_Voice_SetLpfFreq(Voice* self, f32 freq) {
    freq = ut::Clamp(freq, 0.0f, 1.0f);

    if (freq == self->mLpfFreq) {
        return;
    }

    self->mLpfFreq = freq;
    self->mSyncFlag |= Voice::SYNC_AX_LPF;
}
