#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

#pragma use_lmw_stmw off

/* Connects all children with a model. Returns true when at least one of them found something to animate. */
extern "C" bool nw4r_g3d_AnmObjTexSrtNode_Bind(AnmObjTexSrtNode *self, ResMdl mdl) {
    bool bound = false;

    for (int i = 0; i < self->numChildren; i++) {
        AnmObjTexSrtRes *child = self->children[i];
        if (child != NULL) {
            bool childBound = child->Bind(mdl);
            bound = bound || childBound;
            /* note which materials are animated */
            for (u32 j = 0; j < self->numBinding; j++) {
                if (child->TestDefined(j)) {
                    self->binding[j] = 0;
                }
            }
        }
    }
    self->SetAnmFlag(AnmObj::FLAG_ANM_BOUND, true);
    return bound;
}

#pragma cplusplus reset
