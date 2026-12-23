/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Adds a sound to the player. When the player is full, sounds with the lowest priority are stopped to make
 * room. Returns false when all playing sounds are more important. */
extern "C" bool nw4r_snd_SoundPlayer_detail_AppendSound(SoundPlayer* self, BasicSound* sound) {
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
        if (priority < quietest->CalcCurrentPlayerPriority()) {
            lock.Unlock();
            return false;
        }
        quietest->Shutdown();
    }

    /* one list in the order of starting, one in the order of priority */
    self->mSoundList.PushBack(sound);
    self->InsertPriorityList(sound);
    sound->AttachSoundPlayer(self);
    lock.Unlock();
    return true;
}
