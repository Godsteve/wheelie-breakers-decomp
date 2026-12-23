/* lib/libs/nw4r_snd_snd_externalsoundplayer__801FED58.c: nw4r_snd_ExternalSoundPlayer_CanPlaySound. Belongs to lib/libs/nw4r_snd_snd_externalsoundplayer.c, kept apart because its declarations differ from its neighbours'. */
/* 801FED58 size 0xC4 likely: object order, list of BasicSound */
#include "wb/libs.h"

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
