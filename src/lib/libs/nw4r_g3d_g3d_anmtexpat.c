/* lib/libs/nw4r_g3d_g3d_anmtexpat.c  0x80226828-0x80226CD4. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"


/* 80226828 size 0x3C likely: type string AnmObjTexPat, base-class vtable slot */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* Separates the texture change animation from its model. All materials lose their link to the animation data. */
extern "C" void nw4r_g3d_AnmObjTexPat_Release(AnmObjTexPat *self) {
    for (int i = 0; i < self->numBinding; i++) {
        self->binding[i] = BINDING_UNDEFINED;
    }
    self->SetAnmFlag(AnmObj::FLAG_ANM_BOUND, false);
}

#pragma cplusplus reset
#pragma pop

/* 80226864 size 0x8 likely: type string AnmObjTexPat, base-class vtable slot */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* only the node classes have children */
extern "C" AnmObjTexPatRes *nw4r_g3d_AnmObjTexPat_Attach(AnmObjTexPat *self, int index, AnmObjTexPatRes *res) {
    return NULL;
}

#pragma cplusplus reset
#pragma pop

/* 8022686C size 0x8 likely: type string AnmObjTexPat, base-class vtable slot */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* This class has no children, so nothing is removed and NULL is returned. Classes with children replace this
 * function. */
extern "C" AnmObjTexPatRes *nw4r_g3d_AnmObjTexPat_Detach(AnmObjTexPat *self, int index) {
    return NULL;
}

#pragma cplusplus reset
#pragma pop

/* 80226874 size 0x4 likely: type string AnmObjTexPat, base-class vtable slot */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* Does nothing, because this class has no children. Classes with children replace this function. */
extern "C" void nw4r_g3d_AnmObjTexPat_DetachAll(AnmObjTexPat *self) {
}

#pragma cplusplus reset
#pragma pop

/* 80226878 size 0x40 proven: type string AnmObjTexPat, base-class vtable slot */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* Destructor of a texture change animation. */
extern "C" AnmObjTexPat *nw4r_g3d_AnmObjTexPat_dtor(AnmObjTexPat *self, s16 inCharge) {
    if (self != NULL) {
        AnmObj_Destruct(self);
    }
    return self;
}

#pragma cplusplus reset
#pragma pop

/* 802268B8 size 0x64 proven: type string AnmObjTexPatNode, vtable 802A3C98 slot order */
#pragma push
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

/* Destructor of a texture change animation that combines several children. The children are detached first, but
 * not deleted. */
extern "C" AnmObjTexPatNode *nw4r_g3d_AnmObjTexPatNode_dtor(AnmObjTexPatNode *self, s16 inCharge) {
    AnmObjTexPatNode_Destruct(self);
    return self;
}

#pragma cplusplus reset
#pragma pop

/* 8022691C size 0xEC likely: type string AnmObjTexPatOverride, vtable 802A3C50 slot order */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* Puts an animation in place index of the children and returns the one that was there before. */
extern "C" AnmObjTexPatRes *nw4r_g3d_AnmObjTexPatNode_Attach(AnmObjTexPatNode *self, int index, AnmObjTexPatRes *res) {
    AnmObjTexPatRes *old = self->Detach(index);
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
#pragma pop

/* 80226A08 size 0x118 likely: type string AnmObjTexPatOverride, vtable 802A3C50 slot order */
#pragma push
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
#pragma pop

/* 80226B20 size 0x60 likely: type string AnmObjTexPatOverride, vtable 802A3C50 slot order */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* Removes all children. */
extern "C" void nw4r_g3d_AnmObjTexPatOverride_DetachAll(AnmObjTexPatNode *self) {
    for (int i = 0; i < self->numChildren; i++) {
        self->Detach(i);
    }
}

#pragma cplusplus reset
#pragma pop

/* 80226B80 size 0x78 likely: type string AnmObjTexPatNode, vtable 802A3C98 slot order */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* Moves all children on to their next frame. */
extern "C" void nw4r_g3d_AnmObjTexPatNode_UpdateFrame(AnmObjTexPatNode *self) {
    for (int i = 0; i < self->numChildren; i++) {
        if (self->children[i] != NULL) {
            self->children[i]->UpdateFrame();
        }
    }
}

#pragma cplusplus reset
#pragma pop

/* 80226BF8 size 0x88 likely: type string AnmObjTexPatNode, vtable 802A3C98 slot order */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* Sets all children to the given frame. */
extern "C" void nw4r_g3d_AnmObjTexPatNode_SetFrame(AnmObjTexPatNode *self, f32 frame) {
    for (int i = 0; i < self->numChildren; i++) {
        if (self->children[i] != NULL) {
            self->children[i]->SetFrame(frame);
        }
    }
}

#pragma cplusplus reset
#pragma pop

/* 80226C80 size 0x54 likely: type string AnmObjTexPatNode, vtable 802A3C98 slot order */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* Returns the frame of the first child, or 0 without children. */
extern "C" f32 nw4r_g3d_AnmObjTexPatNode_GetFrame(const AnmObjTexPatNode *self) {
    for (int i = 0; i < self->numChildren; i++) {
        if (self->children[i] != NULL) {
            return self->children[i]->GetFrame();
        }
    }
    return 0.0f;
}

#pragma cplusplus reset
#pragma pop
