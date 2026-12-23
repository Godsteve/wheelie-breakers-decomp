/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* the symbol names another function: this is detail_ReadStrmSoundInfo */
extern "C" bool detail_ReadStrmSoundInfo__Q34nw4r3snd12SoundArchiveCFUlPQ44nw4r3snd12SoundArchive13StrmSoundInfo(const SoundArchive* self, u32 id, SoundArchive::StrmSoundInfo* info) {
    return self->mFileReader->ReadStrmSoundInfo(id, info);
}
