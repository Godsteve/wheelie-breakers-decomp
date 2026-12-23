/* lib/libs/nw4r_g3d_g3d_anmchr.c  0x80229274-0x802295D8. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

s32 nw4r_g3d_AnmObjChr_Attach(void);
s32 nw4r_g3d_AnmObjChr_Detach(void);
void nw4r_g3d_AnmObjChr_DetachAll(void);
f32 nw4r_g3d_AnmObjChr_GetWeight(void);
void nw4r_g3d_AnmObjChr_SetWeight(void);

/* 80229274 size 0x3C likely: type string AnmObjChr, base-class vtable slot */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* Separates the bone animation from its model. All nodes lose their link to the animation data. */
extern "C" void nw4r_g3d_AnmObjChr_Release(AnmObjChr *self) {
    for (int i = 0; i < self->numBinding; i++) {
        self->binding[i] = BINDING_UNDEFINED;
    }
    self->SetAnmFlag(AnmObj::FLAG_ANM_BOUND, false);
}

#pragma cplusplus reset
#pragma pop

/* 802292B0 size 0x8 likely: type string AnmObjChr, base-class vtable slot */
s32 nw4r_g3d_AnmObjChr_Attach(void) {
    return 0;
}

/* 802292B8 size 0x8 likely: type string AnmObjChr, base-class vtable slot */
s32 nw4r_g3d_AnmObjChr_Detach(void) {
    return 0;
}

/* 802292C0 size 0x4 likely: type string AnmObjChr, base-class vtable slot */
void nw4r_g3d_AnmObjChr_SetWeight(void) {

}

/* 802292C4 size 0x8 likely: type string AnmObjChr, base-class vtable slot */
f32 nw4r_g3d_AnmObjChr_GetWeight(void) {
    return 0.0f;
}

/* 802292CC size 0x4 likely: type string AnmObjChr, base-class vtable slot */
void nw4r_g3d_AnmObjChr_DetachAll(void) {

}

/* 802292D0 size 0x40 proven: type string AnmObjChr, base-class vtable slot */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* Destructor of a bone animation. */
extern "C" AnmObjChr *nw4r_g3d_AnmObjChr_dtor(AnmObjChr *self, s16 inCharge) {
    if (self != NULL) {
        AnmObj_Destruct(self);
    }
    return self;
}

#pragma cplusplus reset
#pragma pop

/* 80229310 size 0x64 proven: type string AnmObjChrNode, vtable 802A3EF8 slot order */
#pragma push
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

/* Destructor of a bone animation that combines several children. The children are detached first, but not
 * deleted. */
extern "C" AnmObjChrNode *nw4r_g3d_AnmObjChrNode_dtor(AnmObjChrNode *self, s16 inCharge) {
    AnmObjChrNode_Destruct(self);
    return self;
}

#pragma cplusplus reset
#pragma pop

/* 80229374 size 0xEC likely: type string AnmObjChrBlend, vtable 802A3EA0 slot order */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* Puts an animation in place index of the children and returns the one that was there before. */
extern "C" AnmObjChrRes *nw4r_g3d_AnmObjChrNode_Attach(AnmObjChrNode *self, int index, AnmObjChrRes *res) {
    AnmObjChrRes *old = self->Detach(index);
    bool bound = false;

    /* nodes that the new child can animate are now animated by this object, too */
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

/* 80229460 size 0x118 likely: type string AnmObjChrBlend, vtable 802A3EA0 slot order */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* Removes the child in place index and returns it. Afterwards the links to the model are built again from the
 * remaining children. */
extern "C" AnmObjChrRes *nw4r_g3d_AnmObjChrBlend_Detach(AnmObjChrNode *self, int index) {
    AnmObjChrRes *old = self->children[index];

    if (old != NULL) {
        /* tell the child that it has no parent any more */
        old->G3dProc(G3DPROC_DETACH_PARENT, 0, self);
        self->children[index] = NULL;

        bool bound = false;
        for (u32 i = 0; i < self->numBinding; i++) {
            /* does any other child still animate this node? */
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

/* 80229578 size 0x60 likely: type string AnmObjChrBlend, vtable 802A3EA0 slot order */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* Removes all children. */
extern "C" void nw4r_g3d_AnmObjChrBlend_DetachAll(AnmObjChrNode *self) {
    for (int i = 0; i < self->numChildren; i++) {
        self->Detach(i);
    }
}

#pragma cplusplus reset
#pragma pop
