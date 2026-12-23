/* lib/libs/nw4r_snd_snd_sound3dlistener__802067E0.c: nw4r_snd_Sound3DListener_SetVelocity. Belongs to lib/libs/nw4r_snd_snd_sound3dlistener.c, kept apart because its declarations differ from its neighbours'. */
/* 802067E0 size 0x1C likely: copies vec3 to +0x3C */
#include "wb/libs.h"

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
