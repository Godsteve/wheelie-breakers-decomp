/* lib/libs/nw4r_snd_snd_voice_2__80211878.c: nw4r_snd_Voice_Acquire. Belongs to lib/libs/nw4r_snd_snd_voice_2.c, kept apart because its declarations differ from its neighbours'. */
/* 80211878 size 0x23C likely: vtable 802A34BC, up to 4x2 AxVoices, dirty flags at +0xA2 */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Takes channels * voices DSP voices for this voice. When none are free, voices of lower or equal
 * priority may lose theirs.
 * Either all are taken or none. */
extern "C" bool nw4r_snd_Voice_Acquire(Voice* self, int channels, int voices, int priority, Voice::VoiceCallback callback, void* arg) {
    channels = ut::Clamp(channels, CHANNEL_MIN, CHANNEL_MAX);
    voices = ut::Clamp(voices, Voice::VOICES_MIN, Voice::VOICES_MAX);

    ut::InterruptState lock = ut::LockInterrupts();

    /* only two levels of the DSP library are used here: the highest, or a middle one */
    u32 hardwarePriority = (priority == Voice::PRIORITY_MAX) ? AX_PRIORITY_MAX : AX_PRIORITY_MAX / 2 + 1;

    int required = channels * voices;
    AxVoice* voiceTable[CHANNEL_MAX * Voice::VOICES_MAX];

    for (int i = 0; i < required; i++) {
        AxVoice* axVoice = AxVoiceManager::GetInstance().AcquireAxVoice(hardwarePriority, Voice::AxVoiceCallbackFunc, self);

        if (axVoice == NULL) {
            /* count how many DSP voices the voices of lower or equal priority could give up */
            int rest = required - i;
            const VoiceList& voices2 = VoiceManager::GetInstance().GetVoiceList();

            for (VoiceList::ConstIterator it = voices2.GetBeginIter(); it != voices2.GetEndIter(); ++it) {
                if (priority < it->GetPriority()) {
                    break;
                }

                rest -= it->GetAxVoiceCount();
                if (rest <= 0) {
                    break;
                }
            }

            /* not enough: give back what was taken */
            if (rest > 0) {
                for (int j = 0; j < i; j++) {
                    AxVoiceManager::GetInstance().FreeAxVoice(voiceTable[j]);
                }
                lock.Unlock();
                return false;
            }

            /* ask again with one level more, which takes the DSP voice away from another sound */
            u32 wantedPriority = (hardwarePriority == AX_PRIORITY_MAX) ? AX_PRIORITY_MAX : AX_PRIORITY_MAX / 2 + 2;
            axVoice = AxVoiceManager::GetInstance().AcquireAxVoice(wantedPriority, Voice::AxVoiceCallbackFunc, self);
        }

        if (axVoice == NULL) {
            for (int j = 0; j < i; j++) {
                AxVoiceManager::GetInstance().FreeAxVoice(voiceTable[j]);
            }
            lock.Unlock();
            return false;
        }

        voiceTable[i] = axVoice;
    }

    /* all there: sort them by channel */
    int index = 0;
    for (int i = 0; i < channels; i++) {
        for (int j = 0; j < voices; j++) {
            voiceTable[index]->SetPriority(hardwarePriority);
            self->mAxVoice[i][j] = voiceTable[index];
            index++;
        }
    }

    self->InitParam(channels, voices, callback, arg);
    self->mIsActive = true;
    lock.Unlock();
    return true;
}
