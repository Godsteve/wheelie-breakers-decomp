/* lib/libs/nw4r_snd_snd_voice_2__80212780.c: nw4r_snd_Voice_CalcVe. Belongs to lib/libs/nw4r_snd_snd_voice_2.c, kept apart because its declarations differ from its neighbours'. */
/* 80212780 size 0xF0 guess: vtable 802A34BC, up to 4x2 AxVoices, dirty flags at +0xA2 */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r::snd;
using namespace nw4r::snd::detail;
using namespace nw4r;

/* Calculates the volume of every DSP voice for the next step from the voice, the master volume and the values
 * of each output voice. */
extern "C" void nw4r_snd_Voice_CalcVe(Voice* self) {
    f32 baseVolume = 1.0f;
    baseVolume *= self->mVolume;
    baseVolume *= AxManager::GetInstance().GetOutputVolume();

    for (int i = 0; i < self->mVoiceOutCount; i++) {
        f32 volume = baseVolume * self->mVoiceOutParam[i].volume;
        f32 target = volume * self->mVeTargetVolume;
        f32 init = volume * self->mVeInitVolume;

        for (int j = 0; j < self->mChannelCount; j++) {
            AxVoice* axVoice = self->mAxVoice[j][i];
            if (axVoice != NULL) {
                axVoice->SetVe(target, init);
            }
        }
    }
}
