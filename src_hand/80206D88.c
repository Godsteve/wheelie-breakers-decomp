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
