/* game/engine/math_matrix_part2.c  0x8001DC4C-0x8001DE28. File name and borders are suggestions; see docs/regions/engine.md. */
#include "wb/engine.h"

void MTX34RotXYZFIdx__Q24nw4r4mathFPQ34nw4r4math5MTX34fff(Mtx34f *mtx, f32 x, f32 y, f32 z);
void Mtx34_RotateX(Mtx34f *self, f32 radians);
void Mtx34_RotateY(Mtx34f *self, f32 radians);
void Mtx34_RotateZ(Mtx34f *self, f32 radians);
void Mtx34_Scale(Mtx34f *self, Vec3f *scale);
void Mtx34_SetTransColumn(Mtx34f *self, Vec3f *pos);
void Mtx34_Translate(Mtx34f *self, Vec3f *offset);
void PSMTXConcat(Mtx34f *a, Mtx34f *b, Mtx34f *out);
void PSMTXIdentity(Mtx34f *mtx);
void PSMTXScaleApply(Mtx34f *src, Mtx34f *dst, f32 x, f32 y, f32 z);
void PSMTXTransApply(Mtx34f *src, Mtx34f *dst, f32 x, f32 y, f32 z);

/* 8001DC4C size 0x50 proven: multiplies by an x rotation */
/* Adds a rotation around the X axis to the matrix. 40.743664 turns radians into the library's 256 units per
 * turn. */
void Mtx34_RotateX(Mtx34f *self, f32 radians) {
    Mtx34f rotation;

    MTX34RotXYZFIdx__Q24nw4r4mathFPQ34nw4r4math5MTX34fff(&rotation, 40.743664f * radians, 0.0f, 0.0f);
    PSMTXConcat(self, &rotation, self);
}

/* 8001DC9C size 0x54 proven: multiplies by a y rotation */
/* Adds a rotation around the Y axis to the matrix. 40.743664 turns radians into the library's 256 units per
 * turn. */
void Mtx34_RotateY(Mtx34f *self, f32 radians) {
    Mtx34f rotation;

    MTX34RotXYZFIdx__Q24nw4r4mathFPQ34nw4r4math5MTX34fff(&rotation, 0.0f, 40.743664f * radians, 0.0f);
    PSMTXConcat(self, &rotation, self);
}

/* 8001DCF0 size 0x54 proven: multiplies by a z rotation */
/* Adds a rotation around the Z axis to the matrix. 40.743664 turns radians into the library's 256 units per
 * turn. */
void Mtx34_RotateZ(Mtx34f *self, f32 radians) {
    Mtx34f rotation;

    MTX34RotXYZFIdx__Q24nw4r4mathFPQ34nw4r4math5MTX34fff(&rotation, 0.0f, 0.0f, 40.743664f * radians);
    PSMTXConcat(self, &rotation, self);
}

/* 8001DD44 size 0x64 proven: multiplies by a scale */
/* Adds a scaling to the matrix. It is applied before the transform that is already there. */
void Mtx34_Scale(Mtx34f *self, Vec3f *scale) {
    Mtx34f tmp;

    PSMTXIdentity(&tmp);
    PSMTXScaleApply(&tmp, &tmp, scale->x, scale->y, scale->z);
    PSMTXConcat(self, &tmp, self);
}

/* 8001DDA8 size 0x64 proven: multiplies by a translation */
/* Adds a translation to the matrix. The offset is measured along the matrix's own axes, not the world axes. */
void Mtx34_Translate(Mtx34f *self, Vec3f *offset) {
    Mtx34f tmp;

    PSMTXIdentity(&tmp);
    PSMTXTransApply(&tmp, &tmp, offset->x, offset->y, offset->z);
    PSMTXConcat(self, &tmp, self);
}

/* 8001DE0C size 0x1C proven: writes column 3 */
/* Sets the position part of the matrix and leaves rotation and scale as they are. */
void Mtx34_SetTransColumn(Mtx34f *self, Vec3f *pos) {
    f32 z, y, x;

    x = pos->x;
    y = pos->y;
    z = pos->z;

    self->m[0][3] = x;
    self->m[1][3] = y;
    self->m[2][3] = z;
}
