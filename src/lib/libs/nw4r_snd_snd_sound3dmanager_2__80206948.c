/* lib/libs/nw4r_snd_snd_sound3dmanager_2__80206948.c: detail_GetAmbientPriority__Q34nw4r3snd14Sound3DManagerFPCvUl. Belongs to lib/libs/nw4r_snd_snd_sound3dmanager_2.c, kept apart because its declarations differ from its neighbours'. */
/* 80206948 size 0x3C likely: forwards to engine slot 0x10 */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* How much the distance changes the priority of a sound. Without an engine it does not change. */
extern "C" int detail_GetAmbientPriority__Q34nw4r3snd14Sound3DManagerFPCvUl(Sound3DManager* self, const void* ambientArg, u32 soundId) {
    const Sound3DParam* param = static_cast<const Sound3DParam*>(ambientArg);
    int result = 0;
    if (self->positionalEngine_ != NULL) {
        result = self->positionalEngine_->GetAmbientPriority(self, param, soundId);
    }
    return result;
}
