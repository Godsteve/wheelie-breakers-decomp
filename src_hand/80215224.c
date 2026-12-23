/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Starts the prepared wave sound. From now on the sound thread updates this player. */
extern "C" bool nw4r_snd_WsdPlayer_Start(WsdPlayer* self) {
    SoundThreadLock lock;

    SoundThread::GetInstance().RegisterPlayerCallback(self);
    self->mStartedFlag = true;
    lock.Unlock();
    return true;
}
