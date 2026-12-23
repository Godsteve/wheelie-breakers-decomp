/* lib/libs/nw4r_snd_snd_voice_2__80212588.c: nw4r_snd_Voice_SetLoopEnd. Belongs to lib/libs/nw4r_snd_snd_voice_2.c, kept apart because its declarations differ from its neighbours'. */
/* 80212588 size 0x74 likely: vtable 802A34BC, up to 4x2 AxVoices, dirty flags at +0xA2 */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r::snd;
using namespace nw4r::snd::detail;
using namespace nw4r;

/* Sets the loop end for all DSP voices of one channel. */
extern "C" void nw4r_snd_Voice_SetLoopEnd(Voice* self, int channel, const void* base, u32 samples) {
    for (int i = 0; i < self->mVoiceOutCount; i++) {
        AxVoice* axVoice = self->mAxVoice[channel][i];
        if (axVoice != NULL) {
            axVoice->SetLoopEnd(base, samples);
        }
    }
}
