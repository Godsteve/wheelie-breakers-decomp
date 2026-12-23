/* lib/libs/nw4r_snd_snd_strmplayer__8020D9C4.c: nw4r_snd_StrmPlayer_Shutdown. Belongs to lib/libs/nw4r_snd_snd_strmplayer.c, kept apart because its declarations differ from its neighbours'. */
/* 8020D9C4 size 0x90 likely: vtable 802A33E8, object order */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Stops the stream and separates the player from its buffers. */
extern "C" void nw4r_snd_StrmPlayer_Shutdown(StrmPlayer* self) {
    self->Stop();

    SoundThreadLock lock;
    if (!self->mSetupFlag) {
        lock.Unlock();
        return;
    }
    self->mBufferPool = NULL;
    self->mStrmDataLoadTaskPool.DestroyImpl(self->mStrmDataLoadTaskArea, sizeof(self->mStrmDataLoadTaskArea));
    self->mSetupFlag = false;
    lock.Unlock();
}
