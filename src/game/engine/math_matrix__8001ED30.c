/* game/engine/math_matrix__8001ED30.c: Mtx34_Concat. Belongs to game/engine/math_matrix.c, kept apart because its declarations differ from its neighbours'. */
/* 8001ED30 size 0x38 proven: calls PSMTXConcat into a returned matrix */
#include "wb/engine.h"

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
