/* lib/libs/nw4r_snd_snd_wsdplayer__80215224.c: nw4r_snd_WsdPlayer_Start. Belongs to lib/libs/nw4r_snd_snd_wsdplayer.c, kept apart because its declarations differ from its neighbours'. */
/* 80215224 size 0x70 likely: vtable 802A3518, object order */
#include "wb/libs.h"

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
