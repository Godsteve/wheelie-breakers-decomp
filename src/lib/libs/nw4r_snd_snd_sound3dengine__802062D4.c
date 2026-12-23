/* lib/libs/nw4r_snd_snd_sound3dengine__802062D4.c: nw4r_snd_Sound3DEngine_UpdateAmbientParam. Belongs to lib/libs/nw4r_snd_snd_sound3dengine.c, kept apart because its declarations differ from its neighbours'. */
/* 802062D4 size 0x58 guess: builds an update flag mask */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* really the UpdateAmbientParam with the number of voices: it finds out which parts have to be calculated */
extern "C" void nw4r_snd_Sound3DEngine_UpdateAmbientParam(Sound3DEngine* self, const Sound3DManager* manager, const Sound3DParam* param, u32 soundId,
                                                               int voiceOutCount, SoundAmbientParam* ambientParam) {
    u32 updateFlag = Sound3DEngine::CALC_VOLUME | Sound3DEngine::CALC_PRIORITY | Sound3DEngine::CALC_PAN | Sound3DEngine::CALC_FRONT_BACK |
                     Sound3DEngine::CALC_PITCH;
    if (param->controlBits & Sound3DParam::KEEP_VOLUME) {
        updateFlag &= ~Sound3DEngine::CALC_VOLUME;
    }
    if (param->controlBits & Sound3DParam::KEEP_PAN) {
        updateFlag &= ~Sound3DEngine::CALC_PAN;
    }
    if (param->controlBits & Sound3DParam::KEEP_FRONT_BACK) {
        updateFlag &= ~Sound3DEngine::CALC_FRONT_BACK;
    }
    if (param->controlBits & Sound3DParam::KEEP_PRIORITY) {
        updateFlag &= ~Sound3DEngine::CALC_PRIORITY;
    }
    if (param->dopplerAmount == 0) {
        updateFlag &= ~Sound3DEngine::CALC_PITCH;
    }
    self->UpdateAmbientParamByFlag(manager, param, soundId, updateFlag, ambientParam);
}
