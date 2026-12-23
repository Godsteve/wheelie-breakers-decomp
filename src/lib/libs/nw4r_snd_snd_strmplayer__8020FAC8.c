/* lib/libs/nw4r_snd_snd_strmplayer__8020FAC8.c: nw4r_snd_StrmPlayer_SetTrackVolume. Belongs to lib/libs/nw4r_snd_snd_strmplayer.c, kept apart because its declarations differ from its neighbours'. */
/* 8020FAC8 size 0x80 likely: vtable 802A33E8, object order */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Sets the volume of the chosen tracks. Each bit in trackFlags stands for one track. */
extern "C" void nw4r_snd_StrmPlayer_SetTrackVolume(StrmPlayer* self, u32 trackFlags, f32 volume) {
    ut::InterruptLock lock;

    for (int i = 0; i < self->mTrackCount && trackFlags != 0; trackFlags >>= 1, i++) {
        if (trackFlags & 1) {
            self->mTracks[i].volume = volume;
        }
    }
    lock.Unlock();
}
