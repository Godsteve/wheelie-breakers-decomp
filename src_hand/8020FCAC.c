/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Loads one data block. Runs in the task thread. Afterwards the task gives itself back to the pool of its
 * player. */
extern "C" void nw4r_snd_StrmPlayer_StrmDataLoadTask_Execute(StrmPlayer::StrmDataLoadTask* self) {
    if (!self->strmPlayer->LoadStreamData(self->fileStream, self->offset, self->size, self->blockSize, self->bufferBlockIndex, self->needUpdateAdpcmLoop)) {
        self->strmPlayer->SetTaskErrorFlag();
    }

    ut::InterruptLock lock;
    /* this task is done */
    self->strmPlayer->mStrmDataLoadTaskList.Erase(self);

    PoolImpl* pool = &self->strmPlayer->mStrmDataLoadTaskPool;
    if (self != NULL) {
        self->~StrmDataLoadTask();
        pool->FreeImpl(self);
    }
    self->strmPlayer->mLoadTaskCount--;
    lock.Unlock();
}
