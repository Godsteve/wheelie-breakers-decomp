/* lib/libs/nw4r_snd_snd_soundarchiveplayer_2__8020997C.c: nw4r_snd_SoundArchivePlayer_GetSoundPlayer. Belongs to lib/libs/nw4r_snd_snd_soundarchiveplayer_2.c, kept apart because its declarations differ from its neighbours'. */
/* 8020997C size 0x10 likely: +0x3C array, stride 0x5C */
#include "wb/libs.h"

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
