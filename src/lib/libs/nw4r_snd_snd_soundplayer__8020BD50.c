/* lib/libs/nw4r_snd_snd_soundplayer__8020BD50.c: nw4r_snd_SoundPlayer_SetPlayableSoundCount. Belongs to lib/libs/nw4r_snd_snd_soundplayer.c, kept apart because its declarations differ from its neighbours'. */
/* 8020BD50 size 0x90 likely: object order, SoundThread mutex around BasicSound lists */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Sets how many sounds may play at the same time. Sounds above the new limit are stopped, lowest priority
 * first. */
extern "C" void nw4r_snd_SoundPlayer_SetPlayableSoundCount(SoundPlayer* self, int count) {
    SoundThreadLock lock;
    /* the archive sets the highest value */
    self->mPlayableCount = ut::Clamp(count, 0, self->mPlayableLimit);

    while (self->GetPlayingSoundCount() > self->GetPlayableSoundCount()) {
        BasicSound* quietest = self->GetLowestPrioritySound();
        quietest->Shutdown();
    }
    lock.Unlock();
}
