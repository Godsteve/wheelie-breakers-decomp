#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

#pragma use_lmw_stmw off

/* Returns the texture movement for one material, taken from the children. result is used as work memory; its
 * flags are 0 when no child has anything for this material. */
extern "C" const TexSrtAnmResult *nw4r_g3d_AnmObjTexSrtOverride_GetResult(AnmObjTexSrtOverride *self, TexSrtAnmResult *result,
                                                                          u32 index) {
    /* the last child that has something for this material wins */
    for (int i = self->numChildren - 1; i >= 0; i--) {
        AnmObjTexSrtRes *child = self->children[i];
        if (child == NULL || !child->TestExistence(index)) {
            continue;
        }
        const TexSrtAnmResult *childResult = child->GetResult(result, index);
        if (childResult->flags != 0) {
            return childResult;
        }
    }
    result->flags = 0;
    return result;
}

#pragma cplusplus reset
