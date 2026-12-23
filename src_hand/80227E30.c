#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* Puts an animation in place index of the children and returns the one that was there before. */
extern "C" AnmObjTexSrtRes *nw4r_g3d_AnmObjTexSrtNode_Attach(AnmObjTexSrtNode *self, int index, AnmObjTexSrtRes *res) {
    AnmObjTexSrtRes *old = self->Detach(index);
    bool bound = false;

    /* materials that the new child can animate are now animated by this object, too */
    for (u32 i = 0; i < self->numBinding; i++) {
        if (res->TestDefined(i)) {
            self->binding[i] = 0;
            bound = true;
        }
    }
    if (bound) {
        self->SetAnmFlag(AnmObj::FLAG_ANM_BOUND, true);
    }
    self->children[index] = res;
    /* tell the child who its parent is */
    res->G3dProc(G3DPROC_ATTACH_PARENT, 0, self);
    return old;
}

#pragma cplusplus reset
