#ifndef WB_VEC_R3E_H
#define WB_VEC_R3E_H
/* Variant of nw4r_vec3.h (race2/story): operator / and /= write the reciprocal back into the parameter. This gives the
   original float registers (8009B038); a separate local for it does not.
   The inline vector functions of Nintendo's NW4R math library, as reconstructed in the Wii Sports decompilation
   (libs/ogws, CC0). The game's own code was built with them: every psq_l / ps_add / ps_sub / ps_muls0 group comes from here.
   Include it after "#pragma cplusplus on" and the inlining pragmas, outside extern "C".
   Two forms occur in the game. They differ only in the order in which the work registers were declared:
   plain               the first vector is loaded into the highest register (f2, f1 -> f0)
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
    VEC3 operator*(f32 x) const {
        VEC3 out;
        VEC3Scale(&out, this, x);
        return out;
    }
    VEC3 operator/(f32 x) const {
        x = 1 / x;
        return *this * x;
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

/* Scalar helpers of the same library (math_arithmetic.h, math_triangular.h). */
inline f32 FAbs(register f32 x) {
    register f32 ax;
    asm { fabs ax, x }
    return ax;
}
extern "C" {
f32 SinFIdx__Q24nw4r4mathFf(f32 fidx);
f32 CosFIdx__Q24nw4r4mathFf(f32 fidx);
f32 Atan2FIdx__Q24nw4r4mathFff(f32 y, f32 x);
}
#define WB_DEG_TO_FIDX(x) ((x) * (256.0f / 360.0f))
#define WB_RAD_TO_FIDX(x) ((x) * (256.0f / (2.0f * 3.14159265f)))
#define WB_FIDX_TO_DEG(x) ((x) * (360.0f / 256.0f))
#define WB_FIDX_TO_RAD(x) ((x) * (2.0f * 3.14159265f / 256.0f))
inline f32 SinDeg(f32 deg) { return SinFIdx__Q24nw4r4mathFf(WB_DEG_TO_FIDX(deg)); }
inline f32 SinRad(f32 rad) { return SinFIdx__Q24nw4r4mathFf(WB_RAD_TO_FIDX(rad)); }
inline f32 CosDeg(f32 deg) { return CosFIdx__Q24nw4r4mathFf(WB_DEG_TO_FIDX(deg)); }
inline f32 CosRad(f32 rad) { return CosFIdx__Q24nw4r4mathFf(WB_RAD_TO_FIDX(rad)); }
inline f32 Atan2Deg(f32 y, f32 x) { return WB_FIDX_TO_DEG(Atan2FIdx__Q24nw4r4mathFff(y, x)); }
inline f32 Atan2Rad(f32 y, f32 x) { return WB_FIDX_TO_RAD(Atan2FIdx__Q24nw4r4mathFff(y, x)); }
#endif
