/* lib/sdk/rvl_mtx_quat.c  0x80133F0C-0x80133F28. File name and borders are suggestions; see docs/regions/sdk.md. */
#include "wb/sdk.h"


/* 80133F0C size 0x1C proven: scales four floats */
/* assembly in the original source: only paired single instructions, which C has no operators for */
typedef struct Quaternion {
    f32 x, y, z, w;
} Quaternion;

/* Multiplies all four parts of a quaternion with the same factor. */
asm void PSQUATScale(const register Quaternion *quat, register Quaternion *dst, register f32 factor) {
#define xy fp0
#define zw fp2
    nofralloc
    psq_l    xy, 0(quat), 0, 0
    psq_l    zw, 8(quat), 0, 0
    ps_muls0 xy, xy, factor
    ps_muls0 zw, zw, factor
    psq_st   xy, 0(dst), 0, 0
    psq_st   zw, 8(dst), 0, 0
    blr
#undef xy
#undef zw
}
