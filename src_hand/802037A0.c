/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Constructor of a sequence sound. Contains the player and the task that loads the sequence data. */
extern "C" SeqSound* nw4r_snd_SeqSound_ctor(SeqSound* self, SoundInstanceManager<SeqSound>* manager, int priority, int ambientPriority) {
    nw4r_snd_BasicSound_ctor(self, priority, ambientPriority);
    SetVtable(self, nw4r_snd_SeqSound_vtable);
    nw4r_snd_SeqPlayer_ctor(&self->mSeqPlayer);
    /* nothing is loaded yet */
    self->mLoadingFlag = false;
    self->mPreparedFlag = false;
    self->mTempSpecialHandle = NULL;
    self->mManager = manager;
    self->mStartOffset = 0;
    self->mFileStream = NULL;
    /* the load task is idle */
    InitNode(self->mSeqLoadTask.mTaskNode);
    self->mSeqLoadTask.mBusyFlag = false;
    SetVtable(&self->mSeqLoadTask, nw4r_snd_SeqSound_SeqLoadTask_vtable);
    self->mSeqLoadTask.mFileStream = NULL;
    self->mSeqLoadTask.mBuffer = NULL;
    self->mSeqLoadTask.mCallback = NULL;
    self->mSeqLoadTask.mCallbackData = NULL;
    return self;
}
