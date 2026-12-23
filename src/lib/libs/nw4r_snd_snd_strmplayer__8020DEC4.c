/* lib/libs/nw4r_snd_snd_strmplayer__8020DEC4.c: nw4r_snd_StrmPlayer_Stop. Belongs to lib/libs/nw4r_snd_snd_strmplayer.c, kept apart because its declarations differ from its neighbours'. */
/* 8020DEC4 size 0x1C8 likely: vtable 802A33E8, object order */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Stops the stream, cancels all loading and gives back voices, buffers and the file. */
extern "C" void nw4r_snd_StrmPlayer_Stop(StrmPlayer* self) {
    {
        SoundThreadLock lock;
        for (int i = 0; i < StrmPlayer::STRM_TRACK_MAX; i++) {
            if (self->mTracks[i].activeFlag && self->mTracks[i].voice != NULL) {
                self->mTracks[i].voice->Stop();
            }
        }
        if (self->mActiveFlag) {
            SoundThread::GetInstance().UnregisterPlayerCallback(self);
        }
        lock.Unlock();
    }

    /* no task may use the buffers any more */
    TaskManager::GetInstance().CancelTask(&self->mStrmHeaderLoadTask);
    {
        ut::InterruptState lock = ut::LockInterrupts();
        while (!self->mStrmDataLoadTaskList.IsEmpty()) {
            TaskManager::GetInstance().CancelTask(&self->mStrmDataLoadTaskList.GetBack());
        }
        lock.Unlock();
    }

    /* now everything can be returned */
    self->GiveBackStreamBuffers();
    self->GiveBackVoices();
    {
        SoundThreadLock lock;
        if (self->mFileStream != NULL) {
            self->mFileStream->Close();
            self->mFileStream = NULL;
        }
        lock.Unlock();
    }

    self->mStartedFlag = false;
    self->mPreparedFlag = false;
    self->mActiveFlag = false;
}
