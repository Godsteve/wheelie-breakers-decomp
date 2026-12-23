/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Returns the number of sound players in the archive. */
extern "C" u32 nw4r_snd_SoundArchive_GetPlayerCount(const SoundArchive* self) {
    return self->mFileReader->GetPlayerCount();
}
