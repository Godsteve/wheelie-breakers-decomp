#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* AnmObjTexSrt::Release */
static inline void ReleaseBinding(AnmObjTexSrt *self) {
    for (int i = 0; i < self->numBinding; i++) {
        self->binding[i] = BINDING_UNDEFINED;
    }
    self->SetAnmFlag(AnmObj::FLAG_ANM_BOUND, false);
}

/* Separates all children and this object from the model. */
extern "C" void nw4r_g3d_AnmObjTexSrtNode_Release(AnmObjTexSrtNode *self) {
    for (int i = 0; i < self->numChildren; i++) {
        if (self->children[i] != NULL) {
            self->children[i]->Release();
        }
    }
    ReleaseBinding(self);
}

#pragma cplusplus reset
