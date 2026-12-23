/* lib/libs/nw4r_g3d_g3d_anmclr.c  0x80224FCC-0x80225500. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"


/* 80224FCC size 0x3C likely: type string AnmObjMatClr, base-class vtable slot */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* Separates the material colour animation from its model. All materials lose their link to the animation data. */
extern "C" void nw4r_g3d_AnmObjMatClr_Release(AnmObjMatClr *self) {
    for (int i = 0; i < self->numBinding; i++) {
        self->binding[i] = BINDING_UNDEFINED;
    }
    self->SetAnmFlag(AnmObj::FLAG_ANM_BOUND, false);
}

#pragma cplusplus reset
#pragma pop

/* 80225008 size 0x8 likely: type string AnmObjMatClr, base-class vtable slot */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* only the node classes have children */
extern "C" AnmObjMatClrRes *nw4r_g3d_AnmObjMatClr_Attach(AnmObjMatClr *self, int index, AnmObjMatClrRes *res) {
    return NULL;
}

#pragma cplusplus reset
#pragma pop

/* 80225010 size 0x8 likely: type string AnmObjMatClr, base-class vtable slot */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* This class has no children, so nothing is removed and NULL is returned. Classes with children replace this
 * function. */
extern "C" AnmObjMatClrRes *nw4r_g3d_AnmObjMatClr_Detach(AnmObjMatClr *self, int index) {
    return NULL;
}

#pragma cplusplus reset
#pragma pop

/* 80225018 size 0x4 likely: type string AnmObjMatClr, base-class vtable slot */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* Does nothing, because this class has no children. Classes with children replace this function. */
extern "C" void nw4r_g3d_AnmObjMatClr_DetachAll(AnmObjMatClr *self) {
}

#pragma cplusplus reset
#pragma pop

/* 8022501C size 0x40 proven: type string AnmObjMatClr, base-class vtable slot */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* Destructor of a material colour animation. */
extern "C" AnmObjMatClr *nw4r_g3d_AnmObjMatClr_dtor(AnmObjMatClr *self, s16 inCharge) {
    if (self != NULL) {
        AnmObj_Destruct(self);
    }
    return self;
}

#pragma cplusplus reset
#pragma pop

/* 8022505C size 0x64 proven: type string AnmObjMatClrNode, vtable 802A3B78 slot order */
#pragma push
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
#pragma pop

/* 802250C0 size 0xEC likely: type string AnmObjMatClrOverride, vtable 802A3B30 slot order */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* Puts an animation in place index of the children and returns the one that was there before. */
extern "C" AnmObjMatClrRes *nw4r_g3d_AnmObjMatClrNode_Attach(AnmObjMatClrNode *self, int index, AnmObjMatClrRes *res) {
    AnmObjMatClrRes *old = self->Detach(index);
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

/* 802251AC size 0x118 likely: type string AnmObjMatClrOverride, vtable 802A3B30 slot order */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* Removes the child in place index and returns it. Afterwards the links to the model are built again from the
 * remaining children. */
extern "C" AnmObjMatClrRes *nw4r_g3d_AnmObjMatClrOverride_Detach(AnmObjMatClrNode *self, int index) {
    AnmObjMatClrRes *old = self->children[index];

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

/* 802252C4 size 0x60 likely: type string AnmObjMatClrOverride, vtable 802A3B30 slot order */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* Removes all children. */
extern "C" void nw4r_g3d_AnmObjMatClrOverride_DetachAll(AnmObjMatClrNode *self) {
    for (int i = 0; i < self->numChildren; i++) {
        self->Detach(i);
    }
}

#pragma cplusplus reset
#pragma pop

/* 80225324 size 0x78 likely: type string AnmObjMatClrNode, vtable 802A3B78 slot order */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* Moves all children on to their next frame. */
extern "C" void nw4r_g3d_AnmObjMatClrNode_UpdateFrame(AnmObjMatClrNode *self) {
    for (int i = 0; i < self->numChildren; i++) {
        if (self->children[i] != NULL) {
            self->children[i]->UpdateFrame();
        }
    }
}

#pragma cplusplus reset
#pragma pop

/* 8022539C size 0x88 likely: type string AnmObjMatClrNode, vtable 802A3B78 slot order */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* Sets all children to the given frame. */
extern "C" void nw4r_g3d_AnmObjMatClrNode_SetFrame(AnmObjMatClrNode *self, f32 frame) {
    for (int i = 0; i < self->numChildren; i++) {
        if (self->children[i] != NULL) {
            self->children[i]->SetFrame(frame);
        }
    }
}

#pragma cplusplus reset
#pragma pop

/* 80225424 size 0x54 likely: type string AnmObjMatClrNode, vtable 802A3B78 slot order */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* Returns the frame of the first child, or 0 without children. */
extern "C" f32 nw4r_g3d_AnmObjMatClrNode_GetFrame(const AnmObjMatClrNode *self) {
    for (int i = 0; i < self->numChildren; i++) {
        if (self->children[i] != NULL) {
            return self->children[i]->GetFrame();
        }
    }
    return 0.0f;
}

#pragma cplusplus reset
#pragma pop

/* 80225478 size 0x88 likely: type string AnmObjMatClrNode, vtable 802A3B78 slot order */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* Sets the speed of all children: the number of frames they move on per update. */
extern "C" void nw4r_g3d_AnmObjMatClrNode_SetUpdateRate(AnmObjMatClrNode *self, f32 rate) {
    for (int i = 0; i < self->numChildren; i++) {
        if (self->children[i] != NULL) {
            self->children[i]->SetUpdateRate(rate);
        }
    }
}

#pragma cplusplus reset
#pragma pop
