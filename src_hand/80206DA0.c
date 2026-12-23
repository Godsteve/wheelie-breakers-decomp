/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Reads the settings of a wave sound. Returns false for a wrong number. */
extern "C" bool detail_ReadWaveSoundInfo__Q34nw4r3snd12SoundArchiveCFUlPQ44nw4r3snd12SoundArchive13WaveSoundInfo(const SoundArchive* self, u32 id, SoundArchive::WaveSoundInfo* info) {
    return self->mFileReader->ReadWaveSoundInfo(id, info);
}
