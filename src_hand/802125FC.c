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
