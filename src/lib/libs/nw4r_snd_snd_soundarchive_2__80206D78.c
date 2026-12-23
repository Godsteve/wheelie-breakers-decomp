/* lib/libs/nw4r_snd_snd_soundarchive_2__80206D78.c: nw4r_snd_SoundArchive_GetSoundUserParam. Belongs to lib/libs/nw4r_snd_snd_soundarchive_2.c, kept apart because its declarations differ from its neighbours'. */
/* 80206D78 size 0x8 likely: vtable 802A3320, forwards to SoundArchiveFileReader */
#include "wb/libs.h"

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
