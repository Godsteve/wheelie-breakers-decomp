/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Tells all hardware voices whether they play a complete sound from memory or a stream that is loaded piece by piece. */
extern "C" void nw4r_snd_Voice_SetVoiceType(Voice* self, AxVoice::VoiceType type) {
    for (int i = 0; i < self->mChannelCount; i++) {
        for (int j = 0; j < self->mVoiceOutCount; j++) {
            AxVoice* axVoice = self->mAxVoice[i][j];
            if (axVoice != NULL) {
                axVoice->SetVoiceType(type);
            }
        }
    }
}
