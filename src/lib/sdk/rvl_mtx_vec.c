/* lib/sdk/rvl_mtx_vec.c  0x80133CD0-0x80133CF4. File name and borders are suggestions; see docs/regions/sdk.md. */
#include "wb/sdk.h"


/* 80133CD0 size 0x24 proven: ps_sub */
/* assembly in the original source: libs/petari/src/RVL_SDK/mtx/vec.c */
typedef struct Vec {
    f32 x, y, z;
} Vec;

#define V1_XY fp2
#define V1_Z fp3
#define V2_XY fp4
#define V2_Z fp5
#define D1_XY fp6
#define D1_Z fp7

/* Subtracts vec2 from vec1 and writes the result to dst. x and y are handled together, z on its own. */
asm void PSVECSubtract(
    const register Vec *vec1,
    const register Vec *vec2,
          register Vec *dst
)
{
    nofralloc
    psq_l     V1_XY,  0(vec1), 0, 0;
    psq_l     V2_XY,  0(vec2), 0, 0;
    ps_sub  D1_XY, V1_XY, V2_XY;
    psq_st    D1_XY, 0(dst), 0, 0;
    psq_l     V1_Z,   8(vec1), 1, 0;
    psq_l     V2_Z,   8(vec2), 1, 0;
    ps_sub  D1_Z, V1_Z, V2_Z;
    psq_st    D1_Z,  8(dst), 1, 0;

    blr
}
