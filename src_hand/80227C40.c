#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

extern "C" const void *const __vt__Q34nw4r3g3d16AnmObjTexPatNode[];

/* AnmObjTexPatNode::~AnmObjTexPatNode: from here on the object is a AnmObjTexPatNode again, then the children are released */
static inline void AnmObjTexPatNode_Destruct(AnmObjTexPatNode *self) {
    if (self != NULL) {
        *(const void *const **)self = __vt__Q34nw4r3g3d16AnmObjTexPatNode;
        self->DetachAll();
        AnmObjKind_Destruct(self);
    }
}

/* Destructor of a texture change animation that combines several children, where the last one wins. The
 * children are detached first, but not deleted. */
extern "C" AnmObjTexPatOverride *__dt__Q34nw4r3g3d20AnmObjTexPatOverrideFv(AnmObjTexPatOverride *self, s16 inCharge) {
    if (self != NULL) {
        AnmObjTexPatNode_Destruct(self);
    }
    return self;
}

#pragma cplusplus reset
