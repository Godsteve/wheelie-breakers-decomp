/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Removes a data task that was canceled before it started and gives it back to the pool. */
extern "C" void nw4r_snd_StrmPlayer_StrmDataLoadTask_Cancel(StrmPlayer::StrmDataLoadTask* self) {
    ut::InterruptLock lock;
    self->strmPlayer->mStrmDataLoadTaskList.Erase(self);

    PoolImpl* pool = &self->strmPlayer->mStrmDataLoadTaskPool;
    if (self != NULL) {
        self->~StrmDataLoadTask();
        pool->FreeImpl(self);
    }
    lock.Unlock();
}
