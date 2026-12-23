/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Sets the speed of the listener, which is needed for the Doppler effect. */
extern "C" void nw4r_snd_Sound3DListener_SetVelocity(Sound3DListener* self, const math::VEC3& velocity) {
    self->mVelocity = velocity;
}
