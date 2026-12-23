/* wb-flags: -inline auto -ipa file -fp_contract off -Cpp_exceptions off */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Takes a voice for each track. When one is missing, those already taken are given back and false is returned. */
extern "C" bool nw4r_snd_StrmPlayer_AllocVoices(StrmPlayer* self, int voices) {
    ut::AutoInterruptLock lock;

    for (int i = 0; i < self->mTrackCount; i++) {
        StrmPlayer::StrmTrack& track = self->mTracks[i];
        if (!track.activeFlag) {
            continue;
        }
        Voice* voice = nw4r_snd_VoiceManager_AllocVoice(&VoiceManager::GetInstance(), track.info.channelCount, voices, Voice::PRIORITY_MAX, StrmPlayer::VoiceCallbackFunc, &track);
        /* undo everything */
        if (voice == NULL) {
            for (int j = 0; j < i; j++) {
                StrmPlayer::StrmTrack& t = self->mTracks[j];
                if (t.voice != NULL) {
                    t.voice->Free();
                    t.voice = NULL;
                }
            }
            return false;
        }
        track.voice = voice;
        voice->ignoreVoicePitch_ = true;
    }
    return true;
}
