#ifndef WB_VEC_R3A_H
#define WB_VEC_R3A_H
/* Matrix and quaternion part of Nintendo's NW4R math library, next to the vectors of nw4r_vec3.h.
   Based on libs/ogws/include/nw4r/math/math_types.h (CC0). Include it after "#pragma cplusplus on" and the inlining pragmas,
   outside extern "C". WB_VEC3_REVERSED works as described in nw4r_vec3.h. */
#include "wb/nw4r_vec3.h"

struct _MTX34 {
    f32 m[3][4];
};

struct MTX34 : _MTX34 {
    MTX34() {}
};

struct _QUAT {
    f32 x, y, z, w;
};

struct QUAT : _QUAT {
    QUAT() {}
    QUAT(f32 fx, f32 fy, f32 fz, f32 fw) {
        x = fx;
        y = fy;
        z = fz;
        w = fw;
    }
};

/* The game's own matrix and quaternion classes. Their empty destructor (8001DA74 is the out-of-line copy) is visible in the
   code: a function that returns one by value keeps the result pointer in a saved register until after the last call. */
struct CMtx34 : MTX34 {
    CMtx34() {}
    ~CMtx34() {}
};

struct CQuat : QUAT {
    CQuat() {}
    ~CQuat() {}
};

extern "C" {
void PSMTXConcat(const MTX34 *a, const MTX34 *b, MTX34 *out);
void PSMTXMultVec(const MTX34 *mtx, const VEC3 *in, VEC3 *out);
void PSMTXQuat(MTX34 *out, const QUAT *in);
void C_QUATMtx(QUAT *out, const MTX34 *in);
void PSVECNormalize(const VEC3 *in, VEC3 *out);
void PSVECCrossProduct(const VEC3 *a, const VEC3 *b, VEC3 *out);
void MTX34RotXYZFIdx__Q24nw4r4mathFPQ34nw4r4math5MTX34fff(MTX34 *mtx, f32 fx, f32 fy, f32 fz);
f32 FrSqrt__Q24nw4r4mathFf(f32 x);
void Warning__Q24nw4r2dbFPCciPCce(const char *file, int line, const char *format, ...);
extern const char lbl_80267AA4[]; /* "arithmetic.h" */
extern const char lbl_80267A80[]; /* "FSqrt: Input is out of the domain." */
}

/* math_arithmetic.h: FSqrt with the domain check of the library build the game used */
inline f32 FSqrt(f32 x) {
    if (!(x >= 0.0f)) {
        Warning__Q24nw4r2dbFPCciPCce(lbl_80267AA4, 0x273, lbl_80267A80);
    }
    return x <= 0.0f ? 0.0f : x * FrSqrt__Q24nw4r4mathFf(x);
}

inline VEC3 *VEC3Normalize(VEC3 *pOut, const VEC3 *pIn) {
    PSVECNormalize(pIn, pOut);
    return pOut;
}

inline VEC3 *VEC3Cross(VEC3 *pOut, const VEC3 *pA, const VEC3 *pB) {
    PSVECCrossProduct(pA, pB, pOut);
    return pOut;
}

inline VEC3 *VEC3Transform(VEC3 *pOut, const MTX34 *pMtx, const VEC3 *pVec) {
    PSMTXMultVec(pMtx, pVec, pOut);
    return pOut;
}

inline MTX34 *MTX34Mult(MTX34 *pOut, const MTX34 *pA, const MTX34 *pB) {
    PSMTXConcat(pA, pB, pOut);
    return pOut;
}

inline MTX34 *QUATToMTX34(MTX34 *pMtx, const QUAT *pQuat) {
    PSMTXQuat(pMtx, pQuat);
    return pMtx;
}

inline QUAT *MTX34ToQUAT(QUAT *pQuat, const MTX34 *pMtx) {
    C_QUATMtx(pQuat, pMtx);
    return pQuat;
}

/* degrees to a table index of 1/256 turn and more: 256 / 2 pi */
inline MTX34 *MTX34RotXYZRad(MTX34 *pMtx, f32 rx, f32 ry, f32 rz) {
    MTX34RotXYZFIdx__Q24nw4r4mathFPQ34nw4r4math5MTX34fff(pMtx, 40.743664f * rx, 40.743664f * ry, 40.743664f * rz);
    return pMtx;
}
/* GXVert.h: vertex data goes through the write gather pipe */
union WGPipe {
    u8 u8;
    u16 u16;
    u32 u32;
    s8 s8;
    s16 s16;
    s32 s32;
    f32 f32;
};
#define WGPIPE (*(volatile WGPipe *)0xCC008000)

static inline void GXPosition3f32(f32 x, f32 y, f32 z) {
    WGPIPE.f32 = x;
    WGPIPE.f32 = y;
    WGPIPE.f32 = z;
}
static inline void GXColor4u8(u8 r, u8 g, u8 b, u8 a) {
    WGPIPE.u8 = r;
    WGPIPE.u8 = g;
    WGPIPE.u8 = b;
    WGPIPE.u8 = a;
}
static inline void GXTexCoord2u8(u8 s, u8 t) {
    WGPIPE.u8 = s;
    WGPIPE.u8 = t;
}
static inline void GXTexCoord2f32(f32 s, f32 t) {
    WGPIPE.f32 = s;
    WGPIPE.f32 = t;
}

/* OSFastCast.h: conversion formats of the quantization registers 2 to 5 */
static inline void OSInitFastCast(void) {
    asm {
        li r3, 4
        oris r3, r3, 4
        mtspr 0x392, r3
        li r3, 5
        oris r3, r3, 5
        mtspr 0x393, r3
        li r3, 6
        oris r3, r3, 6
        mtspr 0x394, r3
        li r3, 7
        oris r3, r3, 7
        mtspr 0x395, r3
    }
}

#endif
