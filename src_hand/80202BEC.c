/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Pauses or continues the sequence and all notes that are playing. */
extern "C" void nw4r_snd_SeqPlayer_Pause(SeqPlayer* self, bool flag) {
    SoundThreadLock lock;

    self->mPauseFlag = flag;
    for (int i = 0; i < SeqPlayer::TRACK_NUM; i++) {
        SeqTrack* track = self->PlayerTrack(i);
        if (track != NULL) {
            track->PauseAllChannel(flag);
        }
    }
    lock.Unlock();
}
