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
