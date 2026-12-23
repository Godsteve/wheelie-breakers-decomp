#ifndef WB_VEC_R3D_H
#define WB_VEC_R3D_H
/* Inline vector functions of the NW4R math library, second form (see nw4r_vec3.h; source: libs/ogws, CC0).
   Some functions of the game show both register orders in one function. Here both exist side by side:
     operators (+ - * / += -= *= /=)          the first vector is loaded into the lowest register
     VEC3Add, VEC3Sub, VEC3Scale called by name the first vector is loaded into the highest register
   The two sets differ only in the order in which the work registers are declared.
   Other differences to nw4r_vec3.h: operator/ and operator/= store the quotient in their parameter (800640A0, 8006B28C).
   With WB_VEC_LIBRARY defined, or for a build with "-ipa file", the library form of nw4r_vec3.h is used and only the
   extra functions below are added.
   Include after "#pragma cplusplus on" and the inlining pragmas, outside extern "C". */
#ifdef WB_VEC_LIBRARY
#include "wb/nw4r_vec3.h"
#else
struct VEC3;
VEC3 *VEC3AddOp(VEC3 *pOut, const VEC3 *pA, const VEC3 *pB);
VEC3 *VEC3SubOp(VEC3 *pOut, const VEC3 *pA, const VEC3 *pB);
VEC3 *VEC3ScaleOp(VEC3 *pOut, const VEC3 *pIn, f32 scale);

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
    VEC3 operator-() const {
        return VEC3(-x, -y, -z);
    }
    VEC3 operator+(const VEC3 &rRhs) const {
        VEC3 out;
        VEC3AddOp(&out, this, &rRhs);
        return out;
    }
    VEC3 operator-(const VEC3 &rRhs) const {
        VEC3 out;
        VEC3SubOp(&out, this, &rRhs);
        return out;
    }
    VEC3 operator*(f32 x) const {
        VEC3 out;
        VEC3ScaleOp(&out, this, x);
        return out;
    }
    VEC3 operator/(f32 x) const {
        x = 1 / x;
        return *this * x;
    }
    VEC3 &operator+=(const VEC3 &rRhs) {
        VEC3AddOp(this, this, &rRhs);
        return *this;
    }
    VEC3 &operator-=(const VEC3 &rRhs) {
        VEC3SubOp(this, this, &rRhs);
        return *this;
    }
    VEC3 &operator*=(f32 x) {
        VEC3ScaleOp(this, this, x);
        return *this;
    }
    VEC3 &operator/=(f32 x) {
        x = 1 / x;
        return *this *= x;
    }
};

inline VEC3* VEC3Add(register VEC3* pOut, register const VEC3* pA,
                     register const VEC3* pB) {
    register f32 work0, work1, work2;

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

inline VEC3* VEC3AddOp(register VEC3* pOut, register const VEC3* pA,
                     register const VEC3* pB) {
    register f32 work2, work1, work0;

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
    register f32 work0, work1, work2;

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

inline VEC3* VEC3SubOp(register VEC3* pOut, register const VEC3* pA,
                     register const VEC3* pB) {
    register f32 work2, work1, work0;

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
    register f32 work0, work1;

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

inline VEC3* VEC3ScaleOp(register VEC3* pOut, register const VEC3* pIn,
                       register f32 scale) {
    register f32 work1, work0;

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
    register f32 work0, work1, work2;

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
#ifdef WB_VEC3_DOT_REVERSED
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
#ifdef WB_VEC3_DOT_REVERSED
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

#endif

/* the factor may also stand first; it is then loaded after the vector is known */
inline VEC3 operator*(f32 x, const VEC3 &v) {
    VEC3 out;
    VEC3Scale(&out, &v, x);
    return out;
}

/* the library's absolute value; __fabsf gives other registers */
inline f32 FAbs(register f32 x) {
    register f32 ax;

    asm {
        fabs ax, x
    }

    return ax;
}

#endif
