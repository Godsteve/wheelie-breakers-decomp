#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4f.h"

s32 BpcDef_Alloc(BpcNodeDef **out);

/* Takes a free definition from the pool and makes it a group with scale 1. Returns BPC_OK or the error of the
 * pool; out is only set after success. */
s32 BpcDef_CreateGroup(BpcNodeDef **out) {
    BpcNodeDef *def;
    s32 result = BpcDef_Alloc(&def);

    if (result == BPC_OK) {
        *out = def;
        (*out)->type = BPC_NODE_GROUP;
        (*out)->scale.value.x = 1.0f;
        (*out)->scale.value.y = 1.0f;
        (*out)->scale.value.z = 1.0f;
    }
    return result;
}
