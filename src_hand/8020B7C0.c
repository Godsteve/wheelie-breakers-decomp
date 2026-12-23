/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Pauses or continues all sounds of this player. frames is the length of the fade. */
extern "C" void nw4r_snd_SoundPlayer_PauseAllSound(SoundPlayer* self, bool flag, int frames) {
    SoundThreadLock lock;

    for (BasicSoundPlayerPlayList::Iterator it = self->mSoundList.GetBeginIter(); it != self->mSoundList.GetEndIter();) {
        BasicSoundPlayerPlayList::Iterator curr = it++;
        curr->Pause(flag, frames);
    }
    lock.Unlock();
}
