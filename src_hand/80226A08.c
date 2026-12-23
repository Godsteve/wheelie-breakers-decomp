#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* Removes the child in place index and returns it. Afterwards the links to the model are built again from the
 * remaining children. */
extern "C" AnmObjTexPatRes *nw4r_g3d_AnmObjTexPatOverride_Detach(AnmObjTexPatNode *self, int index) {
    AnmObjTexPatRes *old = self->children[index];

    if (old != NULL) {
        /* tell the child that it has no parent any more */
        old->G3dProc(G3DPROC_DETACH_PARENT, 0, self);
        self->children[index] = NULL;

        bool bound = false;
        for (u32 i = 0; i < self->numBinding; i++) {
            /* does any other child still animate this material? */
            u16 state = BINDING_UNDEFINED;
            for (int j = 0; j < self->numChildren; j++) {
                if (self->children[j] != NULL && self->children[j]->TestDefined(i)) {
                    bound = true;
                    state = 0;
                    break;
                }
            }
            self->binding[i] = state;
        }
        /* nothing is left to animate */
        if (!bound) {
            self->SetAnmFlag(AnmObj::FLAG_ANM_BOUND, false);
        }
    }
    return old;
}

#pragma cplusplus reset
