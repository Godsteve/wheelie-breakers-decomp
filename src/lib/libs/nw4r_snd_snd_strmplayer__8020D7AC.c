/* lib/libs/nw4r_snd_snd_strmplayer__8020D7AC.c: nw4r_snd_StrmPlayer_Setup. Belongs to lib/libs/nw4r_snd_snd_strmplayer.c, kept apart because its declarations differ from its neighbours'. */
/* 8020D7AC size 0x218 likely: vtable 802A33E8, object order */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Prepares the player for a stream. Each bit in trackFlags stands for a track that will be played. Takes one
 * buffer for each channel; fails when not enough are free. */
extern "C" StrmPlayer::SetupResult nw4r_snd_StrmPlayer_Setup(StrmPlayer* self, StrmBufferPool* bufferPool, int channels, u32 trackFlags, int voices) {
    SoundThreadLock lock;

    if (self->mSetupFlag) {
        self->ShutdownInline();
    }
    self->InitParam();

    self->mChannelCount = ut::Min<int>(channels, StrmPlayer::STRM_CHANNEL_MAX);

    /* mark the tracks that will be played */
    int trackCount = 0;
    while (trackFlags != 0) {
        if (trackFlags & 1) {
            if (trackCount >= StrmPlayer::STRM_TRACK_MAX) {
                break;
            }
            self->mTracks[trackCount].activeFlag = true;
        }
        trackFlags >>= 1;
        trackCount++;
    }
    /* number of tracks, counted up to the last one in use */
    self->mTrackCount = ut::Min<int>(trackCount, StrmPlayer::STRM_TRACK_MAX);
    if (self->mTrackCount == 0) {
        lock.Unlock();
        return StrmPlayer::SETUP_ERR_NO_TRACK;
    }

    self->mVoiceOutCount = voices;
    self->mBufferPool = bufferPool;
    {
        /* take the buffers */
        ut::InterruptState interruptLock2 = ut::LockInterrupts();
        if (self->mChannelCount > 0) {
            if (!self->TakeStreamBuffers()) {
                interruptLock2.Unlock();
                lock.Unlock();
                return StrmPlayer::START_NO_BUFFER;
            }
            self->hasStreamBuffers_ = true;
        }
        interruptLock2.Unlock();
    }
    self->mSetupFlag = true;
    lock.Unlock();
    return StrmPlayer::SETUP_SUCCESS;
}
