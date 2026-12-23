/* lib/libs/nw4r_snd_snd_strmplayer_2__8020FD7C.c: nw4r_snd_StrmPlayer_StrmDataLoadTask_Cancel. Belongs to lib/libs/nw4r_snd_snd_strmplayer_2.c, kept apart because its declarations differ from its neighbours'. */
/* 8020FD7C size 0x8C likely: vtable 802A33E8, object order */
#include "wb/libs.h"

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
