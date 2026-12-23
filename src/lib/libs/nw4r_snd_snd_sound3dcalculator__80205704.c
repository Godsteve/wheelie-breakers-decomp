/* lib/libs/nw4r_snd_snd_sound3dcalculator__80205704.c: CalcVolumeAndPriority__Q34nw4r3snd17Sound3DCalculatorFRCQ34nw4r3snd14Sound3DManagerRCQ34nw4r3snd15Sound3DListenerRCQ34nw4r3snd12Sound3DParamPfPi. Belongs to lib/libs/nw4r_snd_snd_sound3dcalculator.c, kept apart because its declarations differ from its neighbours'. */
/* 80205704 size 0x140 likely: called by UpdateAmbientParam with listener and ambient arg */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

#include "wb/nw4r_vec3.h"
extern "C" {
f32 PSVECMag(const VEC3* vector);
double pow(double base, double exponent);
}
enum DecayCurve { DECAY_CURVE_NONE, DECAY_CURVE_LOGARITHMIC, DECAY_CURVE_LINEAR };

/* Calculates how loud a sound is at the place of a listener, and how much its priority drops because of that.
 * Up to the "full volume" distance of the listener nothing is lost. Behind it the decay ratio tells how much every
 * unit distance takes away. */
extern "C" void CalcVolumeAndPriority__Q34nw4r3snd17Sound3DCalculatorFRCQ34nw4r3snd14Sound3DManagerRCQ34nw4r3snd15Sound3DListenerRCQ34nw4r3snd12Sound3DParamPfPi(
    const Sound3DManager& manager, const Sound3DListener& listener, const Sound3DParam& param, f32* volume, int* priority) {
    VEC3 relativePosition;
    VEC3Sub(&relativePosition, (const VEC3*)&param.position, (const VEC3*)&listener.mPosition);
    f32 distance = PSVECMag(&relativePosition);

    f32 unitDistance = listener.mUnitDistance;
    f32 decayRatio = param.decayRatio / 256.0f;
    f32 maxVolumeDistance = listener.mMaxVolumeDistance;
    int maxPriorityReduction = manager.GetMaxPriorityReduction();
    u8 decayCurve = param.decayCurve;
    f32 result = 1.0f;
    if (distance > maxVolumeDistance) {
        switch (decayCurve) {
        case DECAY_CURVE_LOGARITHMIC: /* every unit multiplies the volume by the ratio */
            result = (f32)pow(decayRatio, (distance - maxVolumeDistance) / unitDistance);
            break;
        case DECAY_CURVE_LINEAR: /* every unit takes the same amount away */
            result = 1.0f - (1.0f - decayRatio) * ((distance - maxVolumeDistance) / unitDistance);
            if (result < 0.0f) {
                result = 0.0f;
            }
            break;
        }
    }
    *volume = result;
    *priority = -static_cast<int>((1.0f - result) * maxPriorityReduction); /* a quiet sound may be replaced sooner */
}
