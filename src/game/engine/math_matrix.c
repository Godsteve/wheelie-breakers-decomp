/* game/engine/math_matrix.c  0x8001DA70-0x8001DBF0. File name and borders are suggestions; see docs/regions/engine.md. */
#include "wb/engine.h"

M2C_UNK MTX34RotAxisFIdx__Q24nw4r4mathFPQ34nw4r4math5MTX34PCQ34nw4r4math4VEC3f(f32);
M2C_UNK MTX34RotXYZFIdx__Q24nw4r4mathFPQ34nw4r4math5MTX34fff(f32, f32, f32);
void Mtx34_Identity(void);
void Mtx34_Inverse(Mtx34f *self);
void Mtx34_SetRotAxisRad(f32 farg0);
void Mtx34_SetRotXYZRad(f32 farg0, f32 farg1, f32 farg2);
void Mtx34_SetRotXYZRadV(Mtx34f *self, Vec3f *radians);
void Mtx34_SetScale(s32 arg0, void *arg1);
void Mtx34_SetScaleXYZ(Mtx34f *self, f32 x, f32 y, f32 z);
void Mtx34_SetTrans(s32 arg0, void *arg1);
void Mtx34_ctor(void);
s32 Mtx34_dtor(s32 arg0, s32 arg1);
M2C_UNK PSMTXIdentity();
void PSMTXInverse(Mtx34f *src, Mtx34f *dst);
M2C_UNK PSMTXScaleApply(s32, s32, f32, f32, f32);
M2C_UNK PSMTXTransApply(s32, s32, f32, f32, f32);
void __dl__FPv(s32 arg0);

/* 8001DA70 size 0x4 proven: empty constructor run on every matrix */
void Mtx34_ctor(void) {

}

/* 8001DA74 size 0x40 proven: deleting destructor of the matrix type */
s32 Mtx34_dtor(s32 arg0, s32 arg1) {
    if ((arg0 != 0) && (arg1 > 0)) {
        __dl__FPv(arg0);
    }
    return arg0;
}

/* 8001DAB4 size 0x4 proven: tail call to PSMTXIdentity */
#define PSMTXIdentity ((f32 (*)(void))PSMTXIdentity)
void Mtx34_Identity(void) {
    PSMTXIdentity();
}
#undef PSMTXIdentity

/* 8001DAB8 size 0x8 proven: routine computes determinant and cofactors, source = destination */
/* Replaces the matrix by its inverse. */
void Mtx34_Inverse(Mtx34f *self) {
    PSMTXInverse(self, self);
}

/* 8001DAC0 size 0xC tested: degree to index scale, then a one-axis rotation | live: axis Y, 30 degrees in radians: exact rotation matrix */
void Mtx34_SetRotAxisRad(f32 farg0) {
    MTX34RotAxisFIdx__Q24nw4r4mathFPQ34nw4r4math5MTX34PCQ34nw4r4math4VEC3f(40.743664f * farg0);
}

/* 8001DACC size 0x14 proven: three scaled angles to MTX34RotXYZFIdx */
void Mtx34_SetRotXYZRad(f32 farg0, f32 farg1, f32 farg2) {
    MTX34RotXYZFIdx__Q24nw4r4mathFPQ34nw4r4math5MTX34fff(40.743664f * farg0, 40.743664f * farg1, 40.743664f * farg2);
}

/* 8001DAE0 size 0x20 proven: same from a vector */
#define MTX34RotXYZFIdx__Q24nw4r4mathFPQ34nw4r4math5MTX34fff ((void (*)(Mtx34f *mtx, f32 x, f32 y, f32 z))MTX34RotXYZFIdx__Q24nw4r4mathFPQ34nw4r4math5MTX34fff)
/* Makes a rotation matrix from three angles in radians. */
void Mtx34_SetRotXYZRadV(Mtx34f *self, Vec3f *radians) {
    f32 x, y, z;
    z = radians->z;
    y = radians->y;
    x = radians->x;
    /* The library counts 256 units per full turn; 40.743664 = 256 / (2 * pi). */
    MTX34RotXYZFIdx__Q24nw4r4mathFPQ34nw4r4math5MTX34fff(self, 40.743664f * x, 40.743664f * y, 40.743664f * z);
}
#undef MTX34RotXYZFIdx__Q24nw4r4mathFPQ34nw4r4math5MTX34fff

/* 8001DB00 size 0x50 proven: translation matrix from vector */
void Mtx34_SetTrans(s32 arg0, void *arg1) {
    PSMTXIdentity();
    PSMTXTransApply(arg0, arg0, M2C_FIELD(arg1, f32 *, 0), M2C_FIELD(arg1, f32 *, 4), M2C_FIELD(arg1, f32 *, 8));
}

/* 8001DB50 size 0x50 proven: scale matrix from vector */
void Mtx34_SetScale(s32 arg0, void *arg1) {
    PSMTXIdentity();
    PSMTXScaleApply(arg0, arg0, M2C_FIELD(arg1, f32 *, 0), M2C_FIELD(arg1, f32 *, 4), M2C_FIELD(arg1, f32 *, 8));
}

/* 8001DBA0 size 0x50 proven: scale matrix from three floats */
#define PSMTXIdentity ((void (*)(Mtx34f *mtx))PSMTXIdentity)
#define PSMTXScaleApply ((void (*)(Mtx34f *src, Mtx34f *dst, f32 x, f32 y, f32 z))PSMTXScaleApply)
/* Makes a matrix that only scales by x, y and z. */
void Mtx34_SetScaleXYZ(Mtx34f *self, f32 x, f32 y, f32 z) {
    Vec3f scale;

    scale.x = x;
    scale.y = y;
    scale.z = z;
    PSMTXIdentity(self);
    PSMTXScaleApply(self, self, scale.x, scale.y, scale.z);
}
#undef PSMTXIdentity
#undef PSMTXScaleApply
