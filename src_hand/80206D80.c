/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Returns the kind of a sound: sequence, stream or wave. */
extern "C" SoundType nw4r_snd_SoundArchive_GetSoundType(const SoundArchive* self, u32 id) {
    return self->mFileReader->GetSoundType(id);
}
