#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

extern "C" const void *const nw4r_g3d_AnmObjMatClrNode_vtable[];

/* AnmObjMatClrNode::~AnmObjMatClrNode: from here on the object is a AnmObjMatClrNode again, then the children are released */
static inline void AnmObjMatClrNode_Destruct(AnmObjMatClrNode *self) {
    if (self != NULL) {
        *(const void *const **)self = nw4r_g3d_AnmObjMatClrNode_vtable;
        self->DetachAll();
        AnmObjKind_Destruct(self);
    }
}

/* Destructor of a material colour animation that combines several children. The children are detached first,
 * but not deleted. */
extern "C" AnmObjMatClrNode *nw4r_g3d_AnmObjMatClrNode_dtor(AnmObjMatClrNode *self, s16 inCharge) {
    AnmObjMatClrNode_Destruct(self);
    return self;
}

#pragma cplusplus reset
