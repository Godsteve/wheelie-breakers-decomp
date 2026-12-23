/* lib/libs/nw4r_snd_snd_sound3dmanager_2__80206984.c: detail_GetRequiredVoiceOutCount__Q34nw4r3snd14Sound3DManagerFPCvUl. Belongs to lib/libs/nw4r_snd_snd_sound3dmanager_2.c, kept apart because its declarations differ from its neighbours'. */
/* 80206984 size 0x3C likely: forwards to engine slot 0x14 */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* How many voices one channel of a 3D sound needs. Without an engine one is enough. */
extern "C" int detail_GetRequiredVoiceOutCount__Q34nw4r3snd14Sound3DManagerFPCvUl(Sound3DManager* self, const void* ambientArg, u32 soundId) {
    const Sound3DParam* param = static_cast<const Sound3DParam*>(ambientArg);
    int result = 1;
    if (self->positionalEngine_ != NULL) {
        result = self->positionalEngine_->GetRequiredVoiceOutCount(self, param, soundId);
    }
    return result;
}
