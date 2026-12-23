/* lib/libs/nw4r_snd_snd_strmplayer__8020E08C.c: nw4r_snd_StrmPlayer_Pause. Belongs to lib/libs/nw4r_snd_snd_strmplayer.c, kept apart because its declarations differ from its neighbours'. */
/* 8020E08C size 0x68 likely: vtable 802A33E8, object order */
#include "wb/libs.h"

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
