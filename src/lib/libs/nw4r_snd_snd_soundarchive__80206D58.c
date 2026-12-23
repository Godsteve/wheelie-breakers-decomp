/* lib/libs/nw4r_snd_snd_soundarchive__80206D58.c: nw4r_snd_SoundArchive_GetPlayerCount. Belongs to lib/libs/nw4r_snd_snd_soundarchive.c, kept apart because its declarations differ from its neighbours'. */
/* 80206D58 size 0x8 likely: vtable 802A3320, forwards to SoundArchiveFileReader */
#include "wb/libs.h"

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
