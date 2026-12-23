/* lib/libs/nw4r_snd_snd_sound3dmanager_2__80206900.c: detail_UpdateAmbientParam__Q34nw4r3snd14Sound3DManagerFPCvUliPQ34nw4r3snd17SoundAmbientParam. Belongs to lib/libs/nw4r_snd_snd_sound3dmanager_2.c, kept apart because its declarations differ from its neighbours'. */
/* 80206900 size 0x48 likely: forwards to engine slot 0xC */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Called for every playing 3D sound: the engine calculates volume, pan and pitch from the position of the sound. */
extern "C" void detail_UpdateAmbientParam__Q34nw4r3snd14Sound3DManagerFPCvUliPQ34nw4r3snd17SoundAmbientParam(
    Sound3DManager* self, const void* ambientArg, u32 soundId, int voiceOutCount, SoundAmbientParam* ambientParam) {
    const Sound3DParam* param = static_cast<const Sound3DParam*>(ambientArg);
    if (self->positionalEngine_ == NULL) {
        return;
    }
    self->positionalEngine_->UpdateAmbientParam(self, param, soundId, voiceOutCount, ambientParam);
}
