/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Pauses or continues the stream. After a pause the stream waits until all ordered blocks are loaded. */
extern "C" void nw4r_snd_StrmPlayer_Pause(StrmPlayer* self, bool flag) {
    SoundThreadLock lock;

    self->mPauseFlag = flag;
    if (flag) {
        self->mLoadWaitFlag = true;
    }
    self->UpdatePauseStatus();
    lock.Unlock();
}
