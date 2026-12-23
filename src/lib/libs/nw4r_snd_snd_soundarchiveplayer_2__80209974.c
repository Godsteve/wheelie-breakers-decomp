/* lib/libs/nw4r_snd_snd_soundarchiveplayer_2__80209974.c: nw4r_snd_SoundArchivePlayer_GetSoundArchive. Belongs to lib/libs/nw4r_snd_snd_soundarchiveplayer_2.c, kept apart because its declarations differ from its neighbours'. */
/* 80209974 size 0x8 likely: returns +0x10 */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Returns the archive that this player uses. */
extern "C" const SoundArchive& nw4r_snd_SoundArchivePlayer_GetSoundArchive(const SoundArchivePlayer* self) {
    return *self->mSoundArchive;
}
