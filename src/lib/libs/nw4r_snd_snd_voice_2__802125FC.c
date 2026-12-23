/* lib/libs/nw4r_snd_snd_voice_2__802125FC.c: nw4r_snd_Voice_SetLoopFlag. Belongs to lib/libs/nw4r_snd_snd_voice_2.c, kept apart because its declarations differ from its neighbours'. */
/* 802125FC size 0x88 likely: vtable 802A34BC, up to 4x2 AxVoices, dirty flags at +0xA2 */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r::snd;
using namespace nw4r::snd::detail;
using namespace nw4r;

/* Switches the loop on or off for all DSP voices. */
extern "C" void nw4r_snd_Voice_SetLoopFlag(Voice* self, bool loop) {
    for (int i = 0; i < self->mChannelCount; i++) {
        for (int j = 0; j < self->mVoiceOutCount; j++) {
            AxVoice* axVoice = self->mAxVoice[i][j];
            if (axVoice != NULL) {
                axVoice->SetLoopFlag(loop);
            }
        }
    }
}
