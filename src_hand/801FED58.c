/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Tells whether a sound with the given priority could start in this player now. Nothing is stopped yet. */
extern "C" bool nw4r_snd_ExternalSoundPlayer_CanPlaySound(ExternalSoundPlayer* self, int startPriority) {
    if (self->GetPlayableSoundCount() == 0) {
        return false;
    }

    if (self->GetPlayingSoundCount() >= self->GetPlayableSoundCount()) {
        /* the player is full: the new sound must be at least as important as the least important one */
        BasicSound* quietest = self->GetLowestPrioritySound();
        if (quietest == NULL) {
            return false;
        }
        if (startPriority < quietest->CalcCurrentPlayerPriority()) {
            return false;
        }
    }
    return true;
}
