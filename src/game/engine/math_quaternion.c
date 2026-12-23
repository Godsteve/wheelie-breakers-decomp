/* game/engine/math_quaternion.c  0x8001EDB0-0x8001EE34. File name and borders are suggestions; see docs/regions/engine.md. */
#include "wb/engine.h"

void PSQUATNormalize(Quatf *src, Quatf *dst);
void Quat_Copy(Quatf *self, Quatf *other);
void Quat_Normalize(Quatf *self);
void Quat_Set(void *arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3);
void Quat_ctor(void);
void __dl__FPv(s32 arg0);
s32 dtor_8001EDEC(s32 arg0, s32 arg1);

/* 8001EDB0 size 0x4 proven: empty constructor */
void Quat_ctor(void) {

}

/* 8001EDB4 size 0x24 proven: copies four floats */
/* Copies a quaternion. */
void Quat_Copy(Quatf *self, Quatf *other) {
    f32 w, z, y, x;

    x = other->x;
    y = other->y;
    z = other->z;
    w = other->w;

    self->x = x;
    self->y = y;
    self->z = z;
    self->w = w;
}

/* 8001EDD8 size 0x14 proven: stores four floats */
void Quat_Set(void *arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3) {
    M2C_FIELD(arg0, f32 *, 0) = farg0;
    M2C_FIELD(arg0, f32 *, 4) = farg1;
    M2C_FIELD(arg0, f32 *, 8) = farg2;
    M2C_FIELD(arg0, f32 *, 0xC) = farg3;
}

/* 8001EDEC size 0x40 proven: deleting destructor */
s32 dtor_8001EDEC(s32 arg0, s32 arg1) {
    if ((arg0 != 0) && (arg1 > 0)) {
        __dl__FPv(arg0);
    }
    return arg0;
}

/* 8001EE2C size 0x8 proven: routine divides four components by their length */
/* Scales the quaternion to length 1. */
void Quat_Normalize(Quatf *self) {
    PSQUATNormalize(self, self);
}
