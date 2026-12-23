/* lib/libs/nw4r_snd_snd_sound3dmanager_2__80206A40.c: __ct__Q34nw4r3snd12Sound3DParamFv. Belongs to lib/libs/nw4r_snd_snd_sound3dmanager_2.c, kept apart because its declarations differ from its neighbours'. */
/* 80206A40 size 0x28 guess: default 3D parameters */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* The settings of a sound source before anything is known about it: nothing kept fixed, distance decay with the
 * standard curve and ratio, no doppler effect. Position and velocity are not set. */
extern "C" Sound3DParam* __ct__Q34nw4r3snd12Sound3DParamFv(Sound3DParam* self) {
    self->controlBits = 0;
    self->decayCurve = 1;
    self->decayRatio = 128;
    self->dopplerAmount = 0;
    self->userParam = 0;
    self->soundUserParam = 0;
    return self;
}
