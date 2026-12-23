#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

extern "C" const void *const nw4r_g3d_AnmObjChrNode_vtable[];

/* AnmObjChrNode::~AnmObjChrNode: from here on the object is a AnmObjChrNode again, then the children are released */
static inline void AnmObjChrNode_Destruct(AnmObjChrNode *self) {
    if (self != NULL) {
        *(const void *const **)self = nw4r_g3d_AnmObjChrNode_vtable;
        self->DetachAll();
        AnmObjKind_Destruct(self);
    }
}

/* Destructor of a bone animation that mixes several children. The children are detached first, but not deleted. */
extern "C" AnmObjChrBlend *nw4r_g3d_AnmObjChrBlend_dtor(AnmObjChrBlend *self, s16 inCharge) {
    if (self != NULL) {
        AnmObjChrNode_Destruct(self);
    }
    return self;
}

#pragma cplusplus reset
