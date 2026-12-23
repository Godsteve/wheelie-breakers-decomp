/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Starts a sound of this actor without a position in space. setupArg is the "hold" flag that
 * detail_SetupSound packed for this function. */
extern "C" SoundStartable::StartResult SetupSound__Q34nw4r3snd10SoundActorFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfoPv(
    SoundActor* self, SoundHandle* handle, u32 soundId, const SoundStartable::StartInfo* startInfo, void* setupArg) {
    return nw4r_snd_SoundArchivePlayer_detail_SetupSoundImpl(self->mSoundArchivePlayer, handle, soundId, NULL, self, *static_cast<bool*>(setupArg), startInfo);
}
