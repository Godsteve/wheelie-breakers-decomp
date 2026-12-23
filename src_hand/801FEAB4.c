/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Adds a sound to the player. When the player is full, sounds with the lowest priority are stopped to make
 * room. Returns false when all playing sounds are more important. */
extern "C" bool nw4r_snd_ExternalSoundPlayer_AppendSound(ExternalSoundPlayer* self, BasicSound* sound) {
    SoundThreadLock lock;
    int priority = sound->CalcCurrentPlayerPriority();

    /* this player may not play anything */
    if (self->GetPlayableSoundCount() == 0) {
        lock.Unlock();
        return false;
    }

    /* make room */
    while (self->GetPlayingSoundCount() >= self->GetPlayableSoundCount()) {
        BasicSound* quietest = self->GetLowestPrioritySound();
        if (quietest == NULL) {
            lock.Unlock();
            return false;
        }
        /* the new sound is less important than all others */
        if (priority < quietest->CalcCurrentPlayerPriority()) {
            lock.Unlock();
            return false;
        }
        quietest->Shutdown();
    }

    self->mSoundList.PushBack(sound);
    sound->AttachExternalSoundPlayer(self);
    lock.Unlock();
    return true;
}
