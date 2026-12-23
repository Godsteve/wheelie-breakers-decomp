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
