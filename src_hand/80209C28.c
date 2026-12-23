/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Prepares a sound that has no 3D position. Passes everything on to the common function without 3D data. */
extern "C" SoundStartable::StartResult nw4r_snd_SoundArchivePlayer_detail_SetupSound(SoundArchivePlayer* self, SoundHandle* handle, u32 soundId, bool holdFlag,
                                                                                     const SoundStartable::StartInfo* startInfo) {
    return nw4r_snd_SoundArchivePlayer_detail_SetupSoundImpl(self, handle, soundId, NULL, NULL, holdFlag, startInfo);
}
