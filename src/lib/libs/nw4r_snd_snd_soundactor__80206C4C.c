/* lib/libs/nw4r_snd_snd_soundactor__80206C4C.c: detail_SetupSoundWithAmbientInfo__Q34nw4r3snd10SoundActorFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfoPQ54nw4r3snd6detail10BasicSound11AmbientInfoPv. Belongs to lib/libs/nw4r_snd_snd_soundactor.c, kept apart because its declarations differ from its neighbours'. */
/* 80206C4C size 0x1C likely: vtable 802A3300, 4 ExternalSoundPlayers */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Starts a sound of this actor together with the data for the 3D calculation (ambientInfo). setupArg is the "hold"
 * flag that detail_SetupSound packed. */
extern "C" SoundStartable::StartResult detail_SetupSoundWithAmbientInfo__Q34nw4r3snd10SoundActorFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfoPQ54nw4r3snd6detail10BasicSound11AmbientInfoPv(
    SoundActor* self, SoundHandle* handle, u32 soundId, const SoundStartable::StartInfo* startInfo, BasicSound::AmbientInfo* ambientInfo, void* setupArg) {
    return nw4r_snd_SoundArchivePlayer_detail_SetupSoundImpl(self->mSoundArchivePlayer, handle, soundId, ambientInfo, self, *static_cast<bool*>(setupArg), startInfo);
}
