/* lib/libs/nw4r_snd_snd_seqplayer_2__80203154.c: nw4r_snd_SeqPlayer_Update. Belongs to lib/libs/nw4r_snd_snd_seqplayer_2.c, kept apart because its declarations differ from its neighbours'. */
/* 80203154 size 0x10C likely: vtable 802A31B0, object order */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Update from the sound thread, once every 3 ms. Skips forward if asked to, otherwise plays the next 3 ms
 * unless paused. */
extern "C" void nw4r_snd_SeqPlayer_Update(SeqPlayer* self) {
    SoundThreadLock lock;

    if (!self->mActiveFlag) {
        lock.Unlock();
        return;
    }
    if (!self->mStartedFlag) {
        lock.Unlock();
        return;
    }
    if (self->mSkipTickCounter != 0 || self->mSkipTimeCounter > 0.0f) {
        self->SkipTick();
    } else if (!self->mPauseFlag) {
        self->UpdateTick(3);
    }
    self->UpdateChannelParam();
    lock.Unlock();
}
