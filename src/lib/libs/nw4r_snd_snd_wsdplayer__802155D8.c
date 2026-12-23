/* lib/libs/nw4r_snd_snd_wsdplayer__802155D8.c: nw4r_snd_WsdPlayer_Update. Belongs to lib/libs/nw4r_snd_snd_wsdplayer.c, kept apart because its declarations differ from its neighbours'. */
/* 802155D8 size 0x2AC likely: vtable 802A3518, object order */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Update from the sound thread. Starts the note on the first call and ends the player when the note is over. */
extern "C" void nw4r_snd_WsdPlayer_Update(WsdPlayer* self) {
    SoundThreadLock lock;

    if (!self->mActiveFlag) {
        lock.Unlock();
        return;
    }
    if (!self->mStartedFlag) {
        lock.Unlock();
        return;
    }

    if (!self->mPauseFlag) {
        /* the note has ended */
        if (self->mWavePlayFlag && self->mChannel == NULL) {
            self->FinishPlayer();
            lock.Unlock();
            return;
        }
        /* the note was not started yet */
        if (!self->mWavePlayFlag && !self->StartChannel(self->mCallback, self->mCallbackData)) {
            self->FinishPlayer();
            lock.Unlock();
            return;
        }
    }
    self->UpdateChannel();
    lock.Unlock();
}
