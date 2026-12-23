/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Takes a sound out of the player without stopping it. */
extern "C" void nw4r_snd_ExternalSoundPlayer_RemoveSound(ExternalSoundPlayer* self, BasicSound* sound) {
    self->mSoundList.Erase(sound);
    sound->DetachExternalSoundPlayer(self);
}
