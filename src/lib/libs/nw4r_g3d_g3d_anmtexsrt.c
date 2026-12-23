/* lib/libs/nw4r_g3d_g3d_anmtexsrt.c  0x80227D3C-0x802288D0. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"


/* 80227D3C size 0x3C likely: type string AnmObjTexSrt, base-class vtable slot */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* Separates the texture movement animation from its model. All materials lose their link to the animation data. */
extern "C" void nw4r_g3d_AnmObjTexSrt_Release(AnmObjTexSrt *self) {
    for (int i = 0; i < self->numBinding; i++) {
        self->binding[i] = BINDING_UNDEFINED;
    }
    self->SetAnmFlag(AnmObj::FLAG_ANM_BOUND, false);
}

#pragma cplusplus reset
#pragma pop

/* 80227D78 size 0x8 likely: type string AnmObjTexSrt, base-class vtable slot */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* only the node classes have children */
extern "C" AnmObjTexSrtRes *nw4r_g3d_AnmObjTexSrt_Attach(AnmObjTexSrt *self, int index, AnmObjTexSrtRes *res) {
    return NULL;
}

#pragma cplusplus reset
#pragma pop

/* 80227D80 size 0x8 likely: type string AnmObjTexSrt, base-class vtable slot */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* This class has no children, so nothing is removed and NULL is returned. Classes with children replace this
 * function. */
extern "C" AnmObjTexSrtRes *nw4r_g3d_AnmObjTexSrt_Detach(AnmObjTexSrt *self, int index) {
    return NULL;
}

#pragma cplusplus reset
#pragma pop

/* 80227D88 size 0x4 likely: type string AnmObjTexSrt, base-class vtable slot */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* Does nothing, because this class has no children. Classes with children replace this function. */
extern "C" void nw4r_g3d_AnmObjTexSrt_DetachAll(AnmObjTexSrt *self) {
}

#pragma cplusplus reset
#pragma pop

/* 80227D8C size 0x40 proven: type string AnmObjTexSrt, base-class vtable slot */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* Destructor of a texture movement animation. */
extern "C" AnmObjTexSrt *nw4r_g3d_AnmObjTexSrt_dtor(AnmObjTexSrt *self, s16 inCharge) {
    if (self != NULL) {
        AnmObj_Destruct(self);
    }
    return self;
}

#pragma cplusplus reset
#pragma pop

/* 80227DCC size 0x64 proven: type string AnmObjTexSrtNode, vtable 802A3DB8 slot order */
#pragma push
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
#pragma pop

/* 80227E30 size 0xEC likely: type string AnmObjTexSrtOverride, vtable 802A3D70 slot order */
#pragma push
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
#pragma pop

/* 80227F1C size 0x118 likely: type string AnmObjTexSrtOverride, vtable 802A3D70 slot order */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* Removes the child in place index and returns it. Afterwards the links to the model are built again from the
 * remaining children. */
extern "C" AnmObjTexSrtRes *nw4r_g3d_AnmObjTexSrtOverride_Detach(AnmObjTexSrtNode *self, int index) {
    AnmObjTexSrtRes *old = self->children[index];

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

/* 80228034 size 0x60 likely: type string AnmObjTexSrtOverride, vtable 802A3D70 slot order */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* Removes all children. */
extern "C" void nw4r_g3d_AnmObjTexSrtOverride_DetachAll(AnmObjTexSrtNode *self) {
    for (int i = 0; i < self->numChildren; i++) {
        self->Detach(i);
    }
}

#pragma cplusplus reset
#pragma pop

/* 80228094 size 0x78 likely: type string AnmObjTexSrtNode, vtable 802A3DB8 slot order */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* Moves all children on to their next frame. */
extern "C" void nw4r_g3d_AnmObjTexSrtNode_UpdateFrame(AnmObjTexSrtNode *self) {
    for (int i = 0; i < self->numChildren; i++) {
        if (self->children[i] != NULL) {
            self->children[i]->UpdateFrame();
        }
    }
}

#pragma cplusplus reset
#pragma pop

/* 8022810C size 0x88 likely: type string AnmObjTexSrtNode, vtable 802A3DB8 slot order */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* Sets all children to the given frame. */
extern "C" void nw4r_g3d_AnmObjTexSrtNode_SetFrame(AnmObjTexSrtNode *self, f32 frame) {
    for (int i = 0; i < self->numChildren; i++) {
        if (self->children[i] != NULL) {
            self->children[i]->SetFrame(frame);
        }
    }
}

#pragma cplusplus reset
#pragma pop

/* 80228194 size 0x54 likely: type string AnmObjTexSrtNode, vtable 802A3DB8 slot order */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* Returns the frame of the first child, or 0 without children. */
extern "C" f32 nw4r_g3d_AnmObjTexSrtNode_GetFrame(const AnmObjTexSrtNode *self) {
    for (int i = 0; i < self->numChildren; i++) {
        if (self->children[i] != NULL) {
            return self->children[i]->GetFrame();
        }
    }
    return 0.0f;
}

#pragma cplusplus reset
#pragma pop

/* 802281E8 size 0x88 likely: type string AnmObjTexSrtNode, vtable 802A3DB8 slot order */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* Sets the speed of all children: the number of frames they move on per update. */
extern "C" void nw4r_g3d_AnmObjTexSrtNode_SetUpdateRate(AnmObjTexSrtNode *self, f32 rate) {
    for (int i = 0; i < self->numChildren; i++) {
        if (self->children[i] != NULL) {
            self->children[i]->SetUpdateRate(rate);
        }
    }
}

#pragma cplusplus reset
#pragma pop

/* 80228270 size 0x54 likely: type string AnmObjTexSrtNode, vtable 802A3DB8 slot order */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* Returns the speed of the first child, or 1 without children. */
extern "C" f32 nw4r_g3d_AnmObjTexSrtNode_GetUpdateRate(const AnmObjTexSrtNode *self) {
    for (int i = 0; i < self->numChildren; i++) {
        if (self->children[i] != NULL) {
            return self->children[i]->GetUpdateRate();
        }
    }
    return 1.0f;
}

#pragma cplusplus reset
#pragma pop

/* 802282C4 size 0xF0 likely: type string AnmObjTexSrtNode, vtable 802A3DB8 slot order */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

#pragma use_lmw_stmw off

/* Connects all children with a model. Returns true when at least one of them found something to animate. */
extern "C" bool nw4r_g3d_AnmObjTexSrtNode_Bind(AnmObjTexSrtNode *self, ResMdl mdl) {
    bool bound = false;

    for (int i = 0; i < self->numChildren; i++) {
        AnmObjTexSrtRes *child = self->children[i];
        if (child != NULL) {
            bool childBound = child->Bind(mdl);
            bound = bound || childBound;
            /* note which materials are animated */
            for (u32 j = 0; j < self->numBinding; j++) {
                if (child->TestDefined(j)) {
                    self->binding[j] = 0;
                }
            }
        }
    }
    self->SetAnmFlag(AnmObj::FLAG_ANM_BOUND, true);
    return bound;
}

#pragma cplusplus reset
#pragma pop

/* 802283B4 size 0xB8 likely: type string AnmObjTexSrtNode, vtable 802A3DB8 slot order */
#pragma push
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
#pragma pop

/* 8022846C size 0x90 likely: type string AnmObjTexSrtNode, vtable 802A3DB8 slot order */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* Handles messages from the scene: a child was removed elsewhere, or the parent of this object has changed.
 * info is the child or the new parent. */
extern "C" void nw4r_g3d_AnmObjTexSrtNode_G3dProc(AnmObjTexSrtNode *self, u32 task, u32 param, void *info) {
    switch (task) {
    /* find the child and remove it here as well */
    case G3DPROC_CHILD_DETACHED:
        for (int i = 0; i < self->numChildren; i++) {
            if (self->children[i] == info) {
                self->Detach(i);
                return;
            }
        }
        break;
    case G3DPROC_DETACH_PARENT:
        self->parent = NULL;
        break;
    case G3DPROC_ATTACH_PARENT:
        self->parent = (G3dObj *)info;
        break;
    }
}

#pragma cplusplus reset
#pragma pop

/* 802284FC size 0x134 likely: allocates and builds an AnmObjTexSrtOverride */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

#pragma use_lmw_stmw off

extern "C" {
extern const void *const __vt__Q34nw4r3g3d12AnmObjTexSrt[];
extern const void *const nw4r_g3d_AnmObjTexSrtNode_vtable[];
extern const void *const nw4r_g3d_AnmObjTexSrtOverride_vtable[];
u32 GetResMatNumEntries__Q34nw4r3g3d6ResMdlCFv(const ResMdl *self);
void *MEMAllocFromAllocator(MEMAllocator *allocator, u32 size);
}

static inline u32 RoundUp4(u32 size) {
    return (size + 3) & ~3;
}

/* the constructors of the three classes, from the base class down */
static inline void AnmObjTexSrt_Construct(AnmObjTexSrt *self, MEMAllocator *heap, u16 *binding, int numBinding) {
    self->parent = NULL;
    self->heap = heap;
    self->flags = 0;
    *(const void *const **)self = __vt__Q34nw4r3g3d12AnmObjTexSrt;
    self->numBinding = numBinding;
    self->binding = binding;
    self->Release();
}

static inline void AnmObjTexSrtNode_Construct(AnmObjTexSrtNode *self, MEMAllocator *heap, u16 *binding, int numBinding,
                                         AnmObjTexSrtRes **children, int numChildren) {
    AnmObjTexSrt_Construct(self, heap, binding, numBinding);
    *(const void *const **)self = nw4r_g3d_AnmObjTexSrtNode_vtable;
    self->numChildren = numChildren;
    self->children = children;
    for (int i = 0; i < self->numChildren; i++) {
        self->children[i] = NULL;
    }
}

static inline AnmObjTexSrtOverride *AnmObjTexSrtOverride_Construct(AnmObjTexSrtOverride *self, MEMAllocator *heap, u16 *binding, int numBinding,
                                         AnmObjTexSrtRes **children, int numChildren) {
    if (self != NULL) {
        AnmObjTexSrtNode_Construct(self, heap, binding, numBinding, children, numChildren);
        *(const void *const **)self = nw4r_g3d_AnmObjTexSrtOverride_vtable;
    }
    return self;
}

/* the object is followed by its tables: the binding of each material and the children */
extern "C" AnmObjTexSrtOverride *nw4r_g3d_AnmObjTexSrtOverride_Construct(MEMAllocator *allocator, u32 *sizeOut, ResMdl mdl, int numChildren) {
    if (!mdl.IsValid()) {
        return NULL;
    }

    int numBinding = GetResMatNumEntries__Q34nw4r3g3d6ResMdlCFv(&mdl);
    u32 bindingSize = numBinding * sizeof(u16);
    u32 childrenSize = numChildren * sizeof(AnmObjTexSrtRes *);
    u32 bindingOffset = RoundUp4(sizeof(AnmObjTexSrtOverride));
    u32 childrenOffset = RoundUp4(bindingOffset + bindingSize);
    u32 size = RoundUp4(childrenOffset + childrenSize);

    if (sizeOut != NULL) {
        *sizeOut = size;
    }
    if (allocator == NULL) {
        return NULL;
    }

    u8 *block = (u8 *)MEMAllocFromAllocator(allocator, size);
    if (block == NULL) {
        return NULL;
    }
    return AnmObjTexSrtOverride_Construct((AnmObjTexSrtOverride *)block, allocator, (u16 *)(block + bindingOffset), numBinding,
                                         (AnmObjTexSrtRes **)(block + childrenOffset), numChildren);
}

#pragma cplusplus reset
#pragma pop

/* 80228630 size 0xB0 likely: type string AnmObjTexSrtOverride, vtable 802A3D70 slot order */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

#pragma use_lmw_stmw off

/* Returns the texture movement for one material, taken from the children. result is used as work memory; its
 * flags are 0 when no child has anything for this material. */
extern "C" const TexSrtAnmResult *nw4r_g3d_AnmObjTexSrtOverride_GetResult(AnmObjTexSrtOverride *self, TexSrtAnmResult *result,
                                                                          u32 index) {
    /* the last child that has something for this material wins */
    for (int i = self->numChildren - 1; i >= 0; i--) {
        AnmObjTexSrtRes *child = self->children[i];
        if (child == NULL || !child->TestExistence(index)) {
            continue;
        }
        const TexSrtAnmResult *childResult = child->GetResult(result, index);
        if (childResult->flags != 0) {
            return childResult;
        }
    }
    result->flags = 0;
    return result;
}

#pragma cplusplus reset
#pragma pop

/* 802286E0 size 0x1F0 likely: allocates and builds an AnmObjTexSrtRes */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

#pragma use_lmw_stmw off

typedef f32 (*PlayPolicy)(f32 start, f32 end, f32 frame);

/* the part of the texture movement animation file that is needed here */
struct ResAnmTexSrtInfo {
    u8 unk00[0x20];
    /* 0x20 */ u16 numFrame;
    /* 0x22 */ u16 numMaterial;
    u8 unk24[4];
    /* 0x28 */ u32 policy;                      /* what happens at the end: stop or start again */
};

extern "C" {
extern const void *const __vt__Q34nw4r3g3d12AnmObjTexSrt[];
extern const void *const nw4r_g3d_AnmObjTexSrtRes_vtable[];
f32 PlayPolicy_Onetime__Q24nw4r3g3dFfff(f32 start, f32 end, f32 frame);
f32 PlayPolicy_Loop__Q24nw4r3g3dFfff(f32 start, f32 end, f32 frame);
u32 GetResMatNumEntries__Q34nw4r3g3d6ResMdlCFv(const ResMdl *self);
void *MEMAllocFromAllocator(MEMAllocator *allocator, u32 size);
}

struct ResAnmTexSrtHandle;
extern "C" void GetAnmResult__Q34nw4r3g3d12ResAnmTexSrtCFPQ34nw4r3g3d15TexSrtAnmResultUlf(const ResAnmTexSrtHandle *self, TexSrtAnmResult *result, u32 id, f32 frame);

struct ResAnmTexSrtHandle {
    int GetNumFrame() const { return info->numFrame; }
    int GetNumMaterial() const { return info->numMaterial; }
    u32 GetPolicy() const { return info->policy; }

    const ResAnmTexSrtInfo *info;
};
/* function that keeps the time inside the animation: play once, or start again */
inline PlayPolicy GetPlayPolicy(u32 policy) {
    static PlayPolicy policies[] = { PlayPolicy_Onetime__Q24nw4r3g3dFfff, PlayPolicy_Loop__Q24nw4r3g3dFfff };
    return policies[policy];
}

/* The classes below only build the objects. They have the layout of the classes in lib_r4h.h, but set the table of
 * virtual functions themselves, because it has a name of its own in this program. */
struct ObjectBuilder {
    ObjectBuilder(MEMAllocator *allocator, G3dObj *owner) : parent(owner), heap(allocator), flags(0) {}

    /* 0x0 */ const void *const *vtable;
    /* 0x4 */ G3dObj *parent;
    /* 0x8 */ MEMAllocator *heap;
    /* 0xC */ u32 flags;
};

struct AnmObjTexSrtBuilder : public ObjectBuilder {
    AnmObjTexSrtBuilder(MEMAllocator *allocator, u16 *bindingTable, int numEntries)
        : ObjectBuilder(allocator, NULL) {
        vtable = __vt__Q34nw4r3g3d12AnmObjTexSrt;
        numBinding = numEntries;
        binding = bindingTable;
        ((AnmObjTexSrt *)this)->Release();
    }

    /* 0x10 */ int numBinding;
    /* 0x14 */ u16 *binding;
};

struct FrameCtrlBuilder {
    FrameCtrlBuilder(f32 start, f32 end, PlayPolicy policy)
        : frame(0.0f), updateRate(1.0f), startFrame(start), endFrame(end), playPolicy(policy) {}

    /* 0x00 */ f32 frame;
    /* 0x04 */ f32 updateRate;
    /* 0x08 */ f32 startFrame;
    /* 0x0C */ f32 endFrame;
    /* 0x10 */ PlayPolicy playPolicy;
};

struct AnmObjTexSrtResBuilder : public AnmObjTexSrtBuilder, public FrameCtrlBuilder {
    AnmObjTexSrtResBuilder(MEMAllocator *allocator, ResAnmTexSrtHandle res, u16 *bindingTable, int numEntries, TexSrtAnmResult *cache)
        : AnmObjTexSrtBuilder(allocator, bindingTable, numEntries),
          FrameCtrlBuilder(0.0f, res.GetNumFrame(), GetPlayPolicy(res.GetPolicy())) {
        vtable = nw4r_g3d_AnmObjTexSrtRes_vtable;
        resource = res;
        resultCache = cache;
        if (resultCache != NULL) {
            UpdateCache();
        }
    }
    static void *operator new(unsigned long, void *place) { return place; }

    /* works out the results of all bound materials for the current frame */
    void UpdateCache() {
        f32 now = frame;

        for (u32 i = 0; i < numBinding; i++) {
            u16 bound = binding[i];

            if (!(bound & BINDING_UNDEFINED)) {
                u32 id = bound & BINDING_ID_MASK;
                GetAnmResult__Q34nw4r3g3d12ResAnmTexSrtCFPQ34nw4r3g3d15TexSrtAnmResultUlf(&resource, &resultCache[id], id, now);
            }
        }
    }

    /* 0x2C */ ResAnmTexSrtHandle resource;
    /* 0x30 */ TexSrtAnmResult *resultCache;         /* saves work when a frame is asked for more than once */
};

/* Creates the object that plays texture movement animation on a model. Everything is one block of memory: the object, the results
 * of all animated materials if "cache" is set, and the table that gives each material of the model its animation.
 * The size is reported even without an allocator, so that the caller can ask for it first. */
extern "C" AnmObjTexSrtRes *Construct__Q34nw4r3g3d15AnmObjTexSrtResFP12MEMAllocatorPUlQ34nw4r3g3d12ResAnmTexSrtQ34nw4r3g3d6ResMdlb(
    MEMAllocator *allocator, u32 *sizeOut, ResAnmTexSrtHandle res, ResMdl mdl, bool cache) {
    if (res.info == NULL || !mdl.IsValid()) {
        return NULL;
    }

    int numAnimated = res.GetNumMaterial();
    int numBinding = GetResMatNumEntries__Q34nw4r3g3d6ResMdlCFv(&mdl);
    int numResults = cache ? numAnimated : 0;
    u32 bindingSize = numBinding * sizeof(u16);
    u32 cacheSize = numResults * sizeof(TexSrtAnmResult);
    u32 size = sizeof(AnmObjTexSrtResBuilder) + cacheSize + bindingSize;

    if (sizeOut != NULL) {
        *sizeOut = size;
    }
    if (allocator == NULL) {
        return NULL;
    }

    u8 *block = (u8 *)MEMAllocFromAllocator(allocator, size);
    if (block == NULL) {
        return NULL;
    }

    TexSrtAnmResult *resultCache = cache ? (TexSrtAnmResult *)(block + sizeof(AnmObjTexSrtResBuilder)) : NULL;
    u16 *binding = (u16 *)(cacheSize + (block + sizeof(AnmObjTexSrtResBuilder)));
    return (AnmObjTexSrtRes *)new (block) AnmObjTexSrtResBuilder(allocator, res, binding, numBinding, resultCache);
}

#pragma cplusplus reset
#pragma pop
