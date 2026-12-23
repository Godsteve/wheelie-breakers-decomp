/* lib/libs/nw4r_snd_snd_soundarchive_2__80206D80.c: nw4r_snd_SoundArchive_GetSoundType. Belongs to lib/libs/nw4r_snd_snd_soundarchive_2.c, kept apart because its declarations differ from its neighbours'. */
/* 80206D80 size 0x8 likely: vtable 802A3320, forwards to SoundArchiveFileReader */
#include "wb/libs.h"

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
