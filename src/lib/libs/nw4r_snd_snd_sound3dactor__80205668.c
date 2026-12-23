/* lib/libs/nw4r_snd_snd_sound3dactor__80205668.c: SetPosition__Q34nw4r3snd12Sound3DActorFRCQ34nw4r4math4VEC3. Belongs to lib/libs/nw4r_snd_snd_sound3dactor.c, kept apart because its declarations differ from its neighbours'. */
/* 80205668 size 0x50 likely: vtable 802A3278, object order */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

#include "wb/nw4r_vec3.h"

/* Moves the actor. The way since the last call is its velocity (in units per frame), which the doppler effect needs.
 * After the creation or a reset there is no earlier position, so the velocity is left alone once. */
extern "C" void SetPosition__Q34nw4r3snd12Sound3DActorFRCQ34nw4r4math4VEC3(Sound3DActor* self, const math::VEC3& position) {
    if (!self->resetPending_) {
        VEC3Sub((VEC3*)&self->mVelocity, (const VEC3*)&position, (const VEC3*)&self->mPosition);
    }
    self->mPosition = position;
    self->resetPending_ = false;
}
