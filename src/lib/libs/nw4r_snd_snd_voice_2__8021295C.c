/* lib/libs/nw4r_snd_snd_voice_2__8021295C.c: ResetDelta__Q44nw4r3snd6detail5VoiceFv. Belongs to lib/libs/nw4r_snd_snd_voice_2.c, kept apart because its declarations differ from its neighbours'. */
/* 8021295C size 0x80 guess: vtable 802A34BC, up to 4x2 AxVoices, dirty flags at +0xA2 */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Ends the volume ramps of all hardware voices: the volume stays where it is now. */
extern "C" void ResetDelta__Q44nw4r3snd6detail5VoiceFv(Voice* self) {
    for (int i = 0; i < self->mVoiceOutCount; i++) {
        for (int j = 0; j < self->mChannelCount; j++) {
            AxVoice* axVoice = self->mAxVoice[j][i];
            if (axVoice != NULL) {
                axVoice->ResetDelta();
            }
        }
    }
}
