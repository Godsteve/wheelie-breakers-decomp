/* lib/libs/nw4r_snd_snd_soundarchive_2__80206D88.c: nw4r_snd_SoundArchive_ReadSoundInfo. Belongs to lib/libs/nw4r_snd_snd_soundarchive_2.c, kept apart because its declarations differ from its neighbours'. */
/* 80206D88 size 0x8 likely: vtable 802A3320, forwards to SoundArchiveFileReader */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Reads the general settings of a sound. Returns false for a wrong number. */
extern "C" bool nw4r_snd_SoundArchive_ReadSoundInfo(const SoundArchive* self, u32 id, SoundArchive::SoundInfo* info) {
    return self->mFileReader->ReadSoundInfo(id, info);
}
