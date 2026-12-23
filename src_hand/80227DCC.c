#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

extern "C" const void *const nw4r_g3d_AnmObjTexSrtNode_vtable[];

/* AnmObjTexSrtNode::~AnmObjTexSrtNode: from here on the object is a AnmObjTexSrtNode again, then the children are released */
static inline void AnmObjTexSrtNode_Destruct(AnmObjTexSrtNode *self) {
    if (self != NULL) {
        *(const void *const **)self = nw4r_g3d_AnmObjTexSrtNode_vtable;
        self->DetachAll();
        AnmObjKind_Destruct(self);
    }
}

/* Destructor of a texture movement animation that combines several children. The children are detached first,
 * but not deleted. */
extern "C" AnmObjTexSrtNode *nw4r_g3d_AnmObjTexSrtNode_dtor(AnmObjTexSrtNode *self, s16 inCharge) {
    AnmObjTexSrtNode_Destruct(self);
    return self;
}

#pragma cplusplus reset
