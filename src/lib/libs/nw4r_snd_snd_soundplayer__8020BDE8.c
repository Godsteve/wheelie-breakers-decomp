/* lib/libs/nw4r_snd_snd_soundplayer__8020BDE8.c: nw4r_snd_SoundPlayer_detail_CanPlaySound. Belongs to lib/libs/nw4r_snd_snd_soundplayer.c, kept apart because its declarations differ from its neighbours'. */
/* 8020BDE8 size 0xDC likely: object order, SoundThread mutex around BasicSound lists */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Tells whether a sound with the given priority could start in this player now. Nothing is stopped yet. */
extern "C" bool nw4r_snd_SoundPlayer_detail_CanPlaySound(SoundPlayer* self, int startPriority) {
    SoundThreadLock lock;

    if (self->GetPlayableSoundCount() == 0) {
        lock.Unlock();
        return false;
    }

    /* full: the new sound must be at least as important as the least important one */
    if (self->GetPlayingSoundCount() >= self->GetPlayableSoundCount()) {
        BasicSound* quietest = self->GetLowestPrioritySound();
        if (quietest == NULL) {
            lock.Unlock();
            return false;
        }
        if (startPriority < quietest->CalcCurrentPlayerPriority()) {
            lock.Unlock();
            return false;
        }
    }
    lock.Unlock();
    return true;
}
