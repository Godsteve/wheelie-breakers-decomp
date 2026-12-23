/* lib/libs/nw4r_snd_snd_strmplayer_2__8020FCAC.c: nw4r_snd_StrmPlayer_StrmDataLoadTask_Execute. Belongs to lib/libs/nw4r_snd_snd_strmplayer_2.c, kept apart because its declarations differ from its neighbours'. */
/* 8020FCAC size 0xD0 likely: vtable 802A33E8, object order */
#include "wb/libs.h"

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
