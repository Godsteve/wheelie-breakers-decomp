/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Pauses or continues the wave sound and its note. */
extern "C" void nw4r_snd_WsdPlayer_Pause(WsdPlayer* self, bool flag) {
    SoundThreadLock lock;

    self->mPauseFlag = static_cast<u8>(flag);
    if (self->IsChannelActive() && flag != self->mChannel->IsPause()) {
        self->mChannel->Pause(flag);
    }
    lock.Unlock();
}
