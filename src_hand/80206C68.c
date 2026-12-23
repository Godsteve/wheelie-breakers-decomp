/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* an actor as the game sees it: kinds of actors differ in how they start a sound */
class ActorInterface : public SoundStartable {
public:
    virtual StartResult SetupSound(SoundHandle* handle, u32 soundId, const StartInfo* startInfo, void* setupArg) = 0; // 0x14
};
/* Starts a sound. The "hold" flag travels as a pointer, because a class of the game that replaces SetupSound only
 * hands it on and does not need to know what it is. */
extern "C" SoundStartable::StartResult detail_SetupSound__Q34nw4r3snd10SoundActorFPQ34nw4r3snd11SoundHandleUlbPCQ44nw4r3snd14SoundStartable9StartInfo(
    ActorInterface* self, SoundHandle* handle, u32 soundId, bool holdFlag, const SoundStartable::StartInfo* startInfo) {
    bool setupArg = holdFlag;
    return self->SetupSound(handle, soundId, startInfo, &setupArg);
}
