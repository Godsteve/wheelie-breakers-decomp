/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* A voice of a stream has ended or was taken away. In both cases the track must not touch it any more; one that has
 * only stopped playing still belongs to us and is given back first. */
extern "C" void VoiceCallbackFunc__Q44nw4r3snd6detail10StrmPlayerFPQ44nw4r3snd6detail5VoiceQ54nw4r3snd6detail5Voice19VoiceCallbackStatusPv(
    Voice* voice, Voice::VoiceCallbackStatus status, void* arg) {
    ut::InterruptState lock = ut::LockInterrupts();
    StrmPlayer::StrmTrack* track = static_cast<StrmPlayer::StrmTrack*>(arg);
    switch (status) {
    case Voice::CALLBACK_STATUS_FINISH_WAVE:
    case Voice::CALLBACK_STATUS_CANCEL:
        voice->Free();
        track->voice = NULL;
        break;
    case Voice::CALLBACK_STATUS_DROP_VOICE:
    case Voice::CALLBACK_STATUS_DROP_DSP:
        track->voice = NULL;
        break;
    default:
        lock.Unlock();
        return;
    }
    lock.Unlock();
}
