/* lib/libs/nw4r_snd_snd_sound3dcalculator__802059A8.c: CalcPitch__Q34nw4r3snd17Sound3DCalculatorFRCQ34nw4r3snd14Sound3DManagerRCQ34nw4r3snd15Sound3DListenerRCQ34nw4r3snd12Sound3DParamPf. Belongs to lib/libs/nw4r_snd_snd_sound3dcalculator.c, kept apart because its declarations differ from its neighbours'. */
/* 802059A8 size 0x1AC likely: Doppler from velocities */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

#include "wb/nw4r_vec3.h"
extern "C" f32 PSVECMag(const VEC3* vector);

/* Calculates the doppler effect: a sound that comes nearer is higher, one that goes away is lower. The dopplerAmount
 * of the sound (32 = like in nature) makes the effect weaker or stronger. */
extern "C" void CalcPitch__Q34nw4r3snd17Sound3DCalculatorFRCQ34nw4r3snd14Sound3DManagerRCQ34nw4r3snd15Sound3DListenerRCQ34nw4r3snd12Sound3DParamPf(
    const Sound3DManager& manager, const Sound3DListener& listener, const Sound3DParam& param, f32* pitch) {
    f32 soundSpeed = manager.soundSpeed_;
    if (0.0f == soundSpeed) { /* the effect is switched off */
        *pitch = 1.0f;
        return;
    }

    /* direction from the listener to the sound */
    VEC3 direction;
    VEC3Sub(&direction, (const VEC3*)&param.position, (const VEC3*)&listener.mPosition);
    f32 distance = PSVECMag(&direction);
    if (distance > 0.0f) {
        direction /= distance;
    }

    /* speeds along this direction: of the sound towards the listener, and of the listener away from the sound */
    f32 dopplerFactor = param.dopplerAmount / 32.0f;
    f32 sourceSpeed;
    f32 listenerSpeed;
    if (distance > 0.0f) {
        sourceSpeed = -VEC3Dot(&direction, (const VEC3*)&param.velocity);
        listenerSpeed = -VEC3Dot(&direction, (const VEC3*)&listener.mVelocity);
    } else { /* both are at the same place: they can only move apart */
        sourceSpeed = -PSVECMag((const VEC3*)&param.velocity);
        listenerSpeed = PSVECMag((const VEC3*)&listener.mVelocity);
    }
    listenerSpeed *= dopplerFactor;
    sourceSpeed *= dopplerFactor;

    f32 result;
    if (listenerSpeed > soundSpeed) {
        result = 0.0f; /* the sound never reaches the listener */
    } else if (sourceSpeed >= soundSpeed) {
        result = 65535.0f; /* the sound flies faster than sound: as high as possible */
    } else {
        result = (soundSpeed - listenerSpeed) / (soundSpeed - sourceSpeed);
    }
    *pitch = result;
}
