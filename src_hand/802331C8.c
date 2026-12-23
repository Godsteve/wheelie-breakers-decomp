#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* one work area shared by all users; the real variable lives in an unnamed namespace of g3d_workmem.cpp */
static u8 sTemp[0x18000];

/* Returns the shared work memory for billboard matrices. Sorting uses the same memory, so both cannot be used
 * at once. */
extern "C" void *nw4r_g3d_detail_workmem_GetBillboardMtxTemporary(void) {
    return sTemp;
}

#pragma cplusplus reset
