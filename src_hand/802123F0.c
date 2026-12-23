/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r::snd;
using namespace nw4r::snd::detail;
using namespace nw4r;

/* Gives the DSP voices the normal priority again. Voices with priority 1 are left out. */
extern "C" void nw4r_snd_Voice_UpdateVoicesPriority(Voice* self) {
    if (self->mPriority == 1) {
        return;
    }

    for (int i = 0; i < self->mChannelCount; i++) {
        for (int j = 0; j < self->mVoiceOutCount; j++) {
            AxVoice* axVoice = self->mAxVoice[i][j];
            if (axVoice != NULL) {
                axVoice->SetPriority(AX_PRIORITY_MAX / 2 + 1);
            }
        }
    }
}
