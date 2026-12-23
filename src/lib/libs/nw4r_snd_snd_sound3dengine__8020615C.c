/* lib/libs/nw4r_snd_snd_sound3dengine__8020615C.c: nw4r_snd_Sound3DEngine_UpdateAmbientParamByFlag. Belongs to lib/libs/nw4r_snd_snd_sound3dengine.c, kept apart because its declarations differ from its neighbours'. */
/* 8020615C size 0x178 likely: vtable 802A32A8, object order */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Calculates volume, priority, position and pitch of a 3D sound for its listeners. updateFlag tells which of
 * the values are wanted. */
extern "C" void nw4r_snd_Sound3DEngine_UpdateAmbientParamByFlag(Sound3DEngine* self, const Sound3DManager* manager, const Sound3DParam* param, u32 soundId,
                                                          u32 updateFlag, SoundAmbientParam* ambientParam) {
    const Sound3DListenerList& listeners2 = manager->Listeners();
    /* start with the smallest values, the best listener wins */
    if (updateFlag & Sound3DEngine::CALC_VOLUME) {
        ambientParam->volume = 0.0f;
    }
    if (updateFlag & Sound3DEngine::CALC_PRIORITY) {
        ambientParam->priority = -manager->GetMaxPriorityReduction();
    }
    /* with several listeners there is no single direction or relative speed */
    if (listeners2.GetSize() != 1) {
        updateFlag &= ~Sound3DEngine::CALC_PAN;
        updateFlag &= ~Sound3DEngine::CALC_FRONT_BACK;
        updateFlag &= ~Sound3DEngine::CALC_PITCH;
    }

    for (Sound3DListenerList::ConstIterator it = listeners2.GetBeginIter(); it != listeners2.GetEndIter(); it++) {
        const Sound3DListener& listener = *it;
        if (updateFlag & (Sound3DEngine::CALC_VOLUME | Sound3DEngine::CALC_PRIORITY)) {
            f32 volume;
            int priority;
            Sound3DCalculator::CalcVolumeAndPriority(*manager, listener, *param, &volume, &priority);
            if (updateFlag & Sound3DEngine::CALC_VOLUME) {
                /* the listener that hears it loudest counts */
                ambientParam->volume = ut::Max(volume, ambientParam->volume);
            }
            if (updateFlag & Sound3DEngine::CALC_PRIORITY) {
                ambientParam->priority = ut::Max(priority, ambientParam->priority);
            }
        }
        /* position left/right and front/back */
        if (updateFlag & (Sound3DEngine::CALC_PAN | Sound3DEngine::CALC_FRONT_BACK)) {
            f32 pan;
            f32 surroundPan;
            Sound3DCalculator::CalcPan(*manager, listener, *param, self->panSettings_, &pan, &surroundPan);
            if (updateFlag & Sound3DEngine::CALC_PAN) {
                ambientParam->pan = pan;
            }
            if (updateFlag & Sound3DEngine::CALC_FRONT_BACK) {
                ambientParam->surroundPan = surroundPan;
            }
        }
        /* Doppler effect */
        if (updateFlag & Sound3DEngine::CALC_PITCH) {
            f32 pitch;
            Sound3DCalculator::CalcPitch(*manager, listener, *param, &pitch);
            ambientParam->pitch = pitch;
        }
    }
}
