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
