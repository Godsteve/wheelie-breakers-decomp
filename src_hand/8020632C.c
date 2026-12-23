/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Calculates the priority change of a 3D sound before it starts. Distant sounds count less, unless the sound is
 * set to keep its priority. */
extern "C" int nw4r_snd_Sound3DEngine_GetAmbientPriority(Sound3DEngine* self, const Sound3DManager* manager, const Sound3DParam* param, u32 soundId) {
    u32 updateFlag = Sound3DEngine::CALC_PRIORITY | Sound3DEngine::CALC_FIRST_PRIORITY;
    if (param->controlBits & Sound3DParam::KEEP_PRIORITY) {
        updateFlag &= ~Sound3DEngine::CALC_PRIORITY;
    }
    SoundAmbientParam ambientParam;
    self->UpdateAmbientParamByFlag(manager, param, soundId, updateFlag, &ambientParam);
    return ambientParam.priority;
}
