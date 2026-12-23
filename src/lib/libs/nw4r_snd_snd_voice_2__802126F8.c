/* lib/libs/nw4r_snd_snd_voice_2__802126F8.c: nw4r_snd_Voice_SetVoiceType. Belongs to lib/libs/nw4r_snd_snd_voice_2.c, kept apart because its declarations differ from its neighbours'. */
/* 802126F8 size 0x88 likely: vtable 802A34BC, up to 4x2 AxVoices, dirty flags at +0xA2 */
#include "wb/libs.h"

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
