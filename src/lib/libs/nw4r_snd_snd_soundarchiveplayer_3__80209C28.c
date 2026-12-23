/* lib/libs/nw4r_snd_snd_soundarchiveplayer_3__80209C28.c: nw4r_snd_SoundArchivePlayer_detail_SetupSound. Belongs to lib/libs/nw4r_snd_snd_soundarchiveplayer_3.c, kept apart because its declarations differ from its neighbours'. */
/* 80209C28 size 0x14 likely: vtable 802A3340, object order */
#include "wb/libs.h"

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
