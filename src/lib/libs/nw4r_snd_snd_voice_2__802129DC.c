/* lib/libs/nw4r_snd_snd_voice_2__802129DC.c: AxVoiceCallbackFunc__Q44nw4r3snd6detail5VoiceFPQ44nw4r3snd6detail7AxVoiceQ54nw4r3snd6detail7AxVoice21AxVoiceCallbackStatusPv. Belongs to lib/libs/nw4r_snd_snd_voice_2.c, kept apart because its declarations differ from its neighbours'. */
/* 802129DC size 0x150 likely: vtable 802A34BC, up to 4x2 AxVoices, dirty flags at +0xA2 */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* One hardware voice was lost. A sound cannot go on with only a part of its channels, so all the others are given back
 * too and the owner of the voice is told. After DROP_DSP the lost voice is already back at its manager; otherwise it
 * has to be freed here like the rest. */
extern "C" void AxVoiceCallbackFunc__Q44nw4r3snd6detail5VoiceFPQ44nw4r3snd6detail7AxVoiceQ54nw4r3snd6detail7AxVoice21AxVoiceCallbackStatusPv(
    AxVoice* dropVoice, AxVoice::AxVoiceCallbackStatus status, void* arg) {
    Voice* voice = static_cast<Voice*>(arg);
    Voice::VoiceCallbackStatus voiceStatus;
    bool isDropped = false;
    switch (status) {
    case AxVoice::CALLBACK_STATUS_CANCEL:
        voiceStatus = Voice::CALLBACK_STATUS_CANCEL;
        break;
    case AxVoice::CALLBACK_STATUS_DROP_DSP:
        voiceStatus = Voice::CALLBACK_STATUS_DROP_DSP;
        isDropped = true;
        break;
    }
    for (int i = 0; i < voice->mChannelCount; i++) {
        for (int j = 0; j < voice->mVoiceOutCount; j++) {
            AxVoice* axVoice = voice->mAxVoice[i][j];
            if (axVoice == NULL) {
                continue;
            }
            if (axVoice == dropVoice) {
                if (!isDropped) {
                    AxVoiceManager::GetInstance().FreeAxVoice(axVoice);
                }
            } else {
                axVoice->Stop();
                AxVoiceManager::GetInstance().FreeAxVoice(axVoice);
            }
            voice->mAxVoice[i][j] = NULL;
        }
    }
    voice->mIsPause = false;
    voice->mIsStarting = false;
    voice->mChannelCount = 0;
    if (isDropped) {
        voice->Free();
    }
    if (voice->mCallback != NULL) {
        voice->mCallback(voice, voiceStatus, voice->mCallbackArg);
    }
}
