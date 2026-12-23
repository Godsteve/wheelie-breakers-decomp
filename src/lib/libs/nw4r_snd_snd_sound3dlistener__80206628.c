/* lib/libs/nw4r_snd_snd_sound3dlistener__80206628.c: SetMatrix__Q34nw4r3snd15Sound3DListenerFRCQ34nw4r4math5MTX34. Belongs to lib/libs/nw4r_snd_snd_sound3dlistener.c, kept apart because its declarations differ from its neighbours'. */
/* 80206628 size 0x1B8 likely: derives position from the matrix */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

#include "wb/nw4r_vec3.h"
struct Matrix34 { f32 m[3][4]; };

/* Gives the listener a new place and direction. matrix turns world positions into the view of the listener, so the
 * position itself is found by turning its last column back. The way since the last call is the velocity, except the
 * first time, when there is no earlier position. */
extern "C" void SetMatrix__Q34nw4r3snd15Sound3DListenerFRCQ34nw4r4math5MTX34(Sound3DListener* self, const Matrix34& matrix) {
    bool& isFirstPosition = *(bool*)&self->unk54[4];
    _VEC3 oldPosition = *(const _VEC3*)&self->mPosition;

    self->mPosition.x = -(matrix.m[0][0] * matrix.m[0][3] + matrix.m[1][0] * matrix.m[1][3] + matrix.m[2][0] * matrix.m[2][3]);
    self->mPosition.y = -(matrix.m[0][1] * matrix.m[0][3] + matrix.m[1][1] * matrix.m[1][3] + matrix.m[2][1] * matrix.m[2][3]);
    self->mPosition.z = -(matrix.m[0][2] * matrix.m[0][3] + matrix.m[1][2] * matrix.m[1][3] + matrix.m[2][2] * matrix.m[2][3]);

    Matrix34& ownMatrix = *(Matrix34*)self->mMatrix;
    if (isFirstPosition) {
        ownMatrix = matrix;
        isFirstPosition = false;
    } else {
        ownMatrix = matrix;
        VEC3Sub((VEC3*)&self->mVelocity, (const VEC3*)&self->mPosition, (const VEC3*)&oldPosition);
    }
}
