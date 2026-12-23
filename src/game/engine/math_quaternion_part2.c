/* game/engine/math_quaternion_part2.c  0x8001EEA4-0x8001EF4C. File name and borders are suggestions; see docs/regions/engine.md. */
#include "wb/engine.h"

void Quat_Mult(Quatf *out, Quatf *a, Quatf *b);
void Quat_Scale(void *arg0, f32 farg0);

/* 8001EEA4 size 0x74 proven: quaternion product */
/* Multiplies two quaternions: out = a * b, the rotation b followed by a. out may be the same as a or b. */
void Quat_Mult(Quatf *out, Quatf *a, Quatf *b) {
    f32 x = a->w * b->x + a->x * b->w + a->y * b->z - a->z * b->y;
    f32 y = a->w * b->y + a->y * b->w + a->z * b->x - a->x * b->z;
    f32 z = a->w * b->z + a->z * b->w + a->x * b->y - a->y * b->x;
    f32 w = a->w * b->w - a->x * b->x - a->y * b->y - a->z * b->z;

    out->x = x;
    out->y = y;
    out->z = z;
    out->w = w;
}

/* 8001EF18 size 0x34 proven: scales four components */
void Quat_Scale(void *arg0, f32 farg0) {
    M2C_FIELD(arg0, f32 *, 0) = (f32) (M2C_FIELD(arg0, f32 *, 0) * farg0);
    M2C_FIELD(arg0, f32 *, 4) = (f32) (M2C_FIELD(arg0, f32 *, 4) * farg0);
    M2C_FIELD(arg0, f32 *, 8) = (f32) (M2C_FIELD(arg0, f32 *, 8) * farg0);
    M2C_FIELD(arg0, f32 *, 0xC) = (f32) (M2C_FIELD(arg0, f32 *, 0xC) * farg0);
}
