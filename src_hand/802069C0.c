/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* the settings of a sound source before anything is known about it */
inline Sound3DParam* InitSound3DParam(Sound3DParam* param) {
    param->controlBits = 0;
    param->decayCurve = 1;
    param->decayRatio = 128;
    param->dopplerAmount = 0;
    param->userParam = 0;
    param->soundUserParam = 0;
    return param;
}
/* Takes a parameter block for a new 3D sound from the pool. Returns NULL if the caller expects another kind
 * of parameters (seen by the size) or if all blocks are in use. */
extern "C" void* detail_AllocAmbientArg__Q34nw4r3snd14Sound3DManagerFUl(Sound3DManager* self, u32 size) {
    if (size != sizeof(Sound3DParam)) {
        return NULL;
    }
    void* block = self->mParamPool.AllocImpl();
    if (block == NULL) {
        return NULL;
    }
    Sound3DParam* param = static_cast<Sound3DParam*>(block);
    if (param != NULL) {
        param = InitSound3DParam(param);
    }
    return param;
}
