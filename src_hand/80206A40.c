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
