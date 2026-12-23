/* lib/libs/nw4r_snd_snd_voice_2__80212350.c: nw4r_snd_Voice_SetPriority. Belongs to lib/libs/nw4r_snd_snd_voice_2.c, kept apart because its declarations differ from its neighbours'. */
/* 80212350 size 0xA0 likely: vtable 802A34BC, up to 4x2 AxVoices, dirty flags at +0xA2 */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r::snd;
using namespace nw4r::snd::detail;
using namespace nw4r;

/* Sets the priority of the voice and moves it in the priority list. At priority 1 its DSP voices drop below all
 * others, so they are taken away first. */
extern "C" void nw4r_snd_Voice_SetPriority(Voice* self, int priority) {
    self->mPriority = priority;
    VoiceManager::GetInstance().ChangeVoicePriority(self);

    if (self->mPriority != 1) {
        return;
    }

    for (int i = 0; i < self->mChannelCount; i++) {
        for (int j = 0; j < self->mVoiceOutCount; j++) {
            AxVoice* axVoice = self->mAxVoice[i][j];
            if (axVoice != NULL) {
                axVoice->SetPriority(AX_PRIORITY_MAX / 2);
            }
        }
    }
}
