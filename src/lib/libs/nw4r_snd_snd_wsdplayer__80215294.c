/* lib/libs/nw4r_snd_snd_wsdplayer__80215294.c: nw4r_snd_WsdPlayer_Stop. Belongs to lib/libs/nw4r_snd_snd_wsdplayer.c, kept apart because its declarations differ from its neighbours'. */
/* 80215294 size 0x128 likely: vtable 802A3518, object order */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Stops the wave sound. */
extern "C" void nw4r_snd_WsdPlayer_Stop(WsdPlayer* self) {
    SoundThreadLock lock;

    self->FinishPlayer();
    lock.Unlock();
}
