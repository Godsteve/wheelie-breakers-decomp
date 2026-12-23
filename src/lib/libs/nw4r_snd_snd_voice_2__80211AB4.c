/* lib/libs/nw4r_snd_snd_voice_2__80211AB4.c: Free__Q44nw4r3snd6detail5VoiceFv. Belongs to lib/libs/nw4r_snd_snd_voice_2.c, kept apart because its declarations differ from its neighbours'. */
/* 80211AB4 size 0xCC likely: vtable 802A34BC, up to 4x2 AxVoices, dirty flags at +0xA2 */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Gives the hardware voices back, and then this voice itself. Does nothing if it was not in use. */
extern "C" void Free__Q44nw4r3snd6detail5VoiceFv(Voice* self) {
    ut::InterruptState lock = ut::LockInterrupts();
    if (!self->mIsActive) {
        lock.Unlock();
        return;
    }
    for (int i = 0; i < self->mChannelCount; i++) {
        for (int j = 0; j < self->mVoiceOutCount; j++) {
            AxVoice* axVoice = self->mAxVoice[i][j];
            if (axVoice != NULL) {
                AxVoiceManager::GetInstance().FreeAxVoice(axVoice);
                self->mAxVoice[i][j] = NULL;
            }
        }
    }
    self->mChannelCount = 0;
    VoiceManager::GetInstance().FreeVoice(self);
    self->mIsActive = false;
    lock.Unlock();
}
