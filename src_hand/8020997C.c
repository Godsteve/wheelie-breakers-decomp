/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Returns the sound player with the given number. */
extern "C" SoundPlayer& nw4r_snd_SoundArchivePlayer_GetSoundPlayer(SoundArchivePlayer* self, int index) {
    return self->mSoundPlayers[index];
}
