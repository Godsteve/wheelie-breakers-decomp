#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/vec_r3a.h"
extern "C" {
/* Returns the product a * b of two matrices. */
CMtx34 Mtx34_Concat(const CMtx34 *a, const CMtx34 *b) {
    CMtx34 out;

    MTX34Mult(&out, a, b);
    return out;
}
}
#pragma cplusplus reset
