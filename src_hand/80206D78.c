/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Returns the free number that the sound designer gave to a sound. */
extern "C" u32 nw4r_snd_SoundArchive_GetSoundUserParam(const SoundArchive* self, u32 id) {
    return self->mFileReader->GetSoundUserParam(id);
}
