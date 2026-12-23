#ifndef WB_VEC_R3B_H
#define WB_VEC_R3B_H
/* Vector, matrix and quaternion part of Nintendo's NW4R math library, as reconstructed in the Wii Sports decompilation
   (libs/ogws/include/nw4r/math, CC0). Superset of nw4r_vec3.h for engine and race1:
     operator / and /= write the reciprocal back into the parameter (gives the original float registers)
     FSqrt with the domain check of the library build the game used, matrix and quaternion types
   Include it after "#pragma cplusplus on" and the inlining pragmas, outside extern "C".
   WB_VEC3_REVERSED    the first vector is loaded into the lowest register (f0, f1 -> f2); define it before the include */
// Forward declarations
struct VEC3;
VEC3* VEC3Add(VEC3* pOut, const VEC3* pA, const VEC3* pB);
VEC3* VEC3Sub(VEC3* pOut, const VEC3* pA, const VEC3* pB);
VEC3* VEC3Scale(VEC3* pOut, const VEC3* pIn, f32 scale);

// Provides a POD type that can be upcasted to the real structure.
// (Has the added benefit of forcing struct copies to use lwz/stw.)
struct _VEC3 {
    f32 x, y, z;
};

struct VEC3 : _VEC3 {
    VEC3() {}
    VEC3(f32 fx, f32 fy, f32 fz) {
        x = fx;
        y = fy;
        z = fz;
    }
    VEC3(const _VEC3& rVec) {
        x = rVec.x;
        y = rVec.y;
        z = rVec.z;
    }
    VEC3(const f32* pData) {
        x = pData[0];
        y = pData[1];
        z = pData[2];
    }


    f32 LenSq() const {
        return x * x + y * y + z * z;
    }

    VEC3 operator-() const {
        return VEC3(-x, -y, -z);
    }

    VEC3 operator+(const VEC3& rRhs) const {
        VEC3 out;
        VEC3Add(&out, this, &rRhs);
        return out;
    }
    VEC3 operator-(const VEC3& rRhs) const {
        VEC3 out;
        VEC3Sub(&out, this, &rRhs);
        return out;
    }

    VEC3& operator+=(const VEC3& rRhs) {
        VEC3Add(this, this, &rRhs);
        return *this;
    }
    VEC3& operator-=(const VEC3& rRhs) {
        VEC3Sub(this, this, &rRhs);
        return *this;
    }
    VEC3& operator*=(f32 x) {
        VEC3Scale(this, this, x);
        return *this;
    }
    VEC3& operator/=(f32 x) {
        x = 1 / x;
        return *this *= x;
    }

    bool operator==(const VEC3& rRhs) const {
        return x == rRhs.x && y == rRhs.y && z == rRhs.z;
    }
    bool operator!=(const VEC3& rRhs) const {
        return x != rRhs.x || y != rRhs.y || z != rRhs.z;
    }
};

inline VEC3* VEC3Add(register VEC3* pOut, register const VEC3* pA,
                     register const VEC3* pB) {
#ifdef WB_VEC3_REVERSED
    register f32 work2, work1, work0;
#else
    register f32 work0, work1, work2;
#endif

    asm {
        // Add XY
        psq_l  work0, VEC3.x(pA),   0, 0
        psq_l  work1, VEC3.x(pB),   0, 0
        ps_add work2, work0, work1
        psq_st work2, VEC3.x(pOut), 0, 0
        
        // Add Z
        psq_l  work0, VEC3.z(pA),   1, 0
        psq_l  work1, VEC3.z(pB),   1, 0
        ps_add work2, work0, work1
        psq_st work2, VEC3.z(pOut), 1, 0
    }

    return pOut;
}

inline VEC3* VEC3Sub(register VEC3* pOut, register const VEC3* pA,
                     register const VEC3* pB) {
#ifdef WB_VEC3_REVERSED
    register f32 work2, work1, work0;
#else
    register f32 work0, work1, work2;
#endif

    asm {
        // Sub XY
        psq_l  work0, VEC3.x(pA),   0, 0
        psq_l  work1, VEC3.x(pB),   0, 0
        ps_sub work2, work0, work1
        psq_st work2, VEC3.x(pOut), 0, 0
        
        // Sub Z
        psq_l  work0, VEC3.z(pA),   1, 0
        psq_l  work1, VEC3.z(pB),   1, 0
        ps_sub work2, work0, work1
        psq_st work2, VEC3.z(pOut), 1, 0
    }

    return pOut;
}

inline VEC3* VEC3Scale(register VEC3* pOut, register const VEC3* pIn,
                       register f32 scale) {
#ifdef WB_VEC3_REVERSED
    register f32 work1, work0;
#else
    register f32 work0, work1;
#endif

    asm {
        // Scale XY
        psq_l    work0, VEC3.x(pIn),  0, 0
        ps_muls0 work1, work0, scale
        psq_st   work1, VEC3.x(pOut), 0, 0

        // Scale Z
        psq_l    work0, VEC3.z(pIn),  1, 0
        ps_muls0 work1, work0, scale
        psq_st   work1, VEC3.z(pOut), 1, 0
    }

    return pOut;
}

inline VEC3* VEC3Lerp(register VEC3* pOut, register const VEC3* pVec1,
                      register const VEC3* pVec2, register f32 t) {
#ifdef WB_VEC3_REVERSED
    register f32 work2, work1, work0;
#else
    register f32 work0, work1, work2;
#endif

    asm {
        // X/Y delta
        psq_l  work0, VEC3.x(pVec1), 0, 0
        psq_l  work1, VEC3.x(pVec2), 0, 0
        ps_sub work2, work1, work0
        // Scale with time and add to v0
        ps_madds0 work2, work2, t, work0
        psq_st    work2, VEC3.x(pOut), 0, 0
        
        // Z delta
        psq_l  work0, VEC3.z(pVec1), 1, 0
        psq_l  work1, VEC3.z(pVec2), 1, 0
        ps_sub work2, work1, work0
        // Scale with time and add to v0
        ps_madds0 work2, work2, t, work0
        psq_st    work2, VEC3.z(pOut), 1, 0
    }

    return pOut;
}

inline f32 VEC3Dot(register const VEC3* pA, register const VEC3* pB) {
    register f32 dot;
#ifdef WB_VEC3_REVERSED
    register f32 work3, work2, work1, work0;
#else
    register f32 work0, work1, work2, work3;
#endif

    asm {
        // YZ product
        psq_l  work0, VEC3.y(pA), 0, 0
        psq_l  work1, VEC3.y(pB), 0, 0
        ps_mul work0, work0, work1
        
        // X product + YZ product
        psq_l   work3, VEC3.x(pA), 1, 0
        psq_l   work2, VEC3.x(pB), 1, 0
        ps_madd work1, work3, work2, work0
        
        // Dot product
        ps_sum0 dot, work1, work0, work0
    }

    return dot;
}

inline f32 VEC3LenSq(register const VEC3* pVec) {
#ifdef WB_VEC3_REVERSED
    register f32 work2, work1, work0;
#else
    register f32 work0, work1, work2;
#endif

    asm {
        // Square XY
        psq_l  work0, VEC3.x(pVec), 0, 0
        ps_mul work0, work0, work0

        // Square Z
        lfs     work1, VEC3.z(pVec)
        ps_madd work2, work1, work1, work0

        // Sum products
        ps_sum0 work2, work2, work0, work0
    }

    return work2;
}

/* Not members: Racer_UpdateSpin (8002E9BC) and Racer_UpdateSlowdown (8002EFBC) evaluate the factor and copy the arguments of an inner
   call in the order of a free function. */
inline VEC3 operator*(const VEC3 &rVec, f32 x) {
    VEC3 out;
    VEC3Scale(&out, &rVec, x);
    return out;
}
inline VEC3 operator/(const VEC3 &rVec, f32 x) {
    x = 1 / x;
    return rVec * x;
}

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
#endif
