/* lib/libs/nw4r_g3d_g3d_anmchr_2__80229C7C.c: nw4r_g3d_AnmObjChrBlend_Construct. Belongs to lib/libs/nw4r_g3d_g3d_anmchr_2.c, kept apart because its declarations differ from its neighbours'. */
/* 80229C7C size 0x174 likely: allocates and builds an AnmObjChrBlend */
#include "wb/libs.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

#pragma use_lmw_stmw off

extern "C" {
extern const void *const __vt__Q34nw4r3g3d9AnmObjChr[];
extern const void *const nw4r_g3d_AnmObjChrNode_vtable[];
extern const void *const nw4r_g3d_AnmObjChrBlend_vtable[];
u32 GetResNodeNumEntries__Q34nw4r3g3d6ResMdlCFv(const ResMdl *self);
void *MEMAllocFromAllocator(MEMAllocator *allocator, u32 size);
}

static inline u32 RoundUp4(u32 size) {
    return (size + 3) & ~3;
}

/* the constructors of the three classes, from the base class down */
static inline void AnmObjChr_Construct(AnmObjChr *self, MEMAllocator *heap, u16 *binding, int numBinding) {
    self->parent = NULL;
    self->heap = heap;
    self->flags = 0;
    *(const void *const **)self = __vt__Q34nw4r3g3d9AnmObjChr;
    self->numBinding = numBinding;
    self->binding = binding;
    self->Release();
}

static inline void AnmObjChrNode_Construct(AnmObjChrNode *self, MEMAllocator *heap, u16 *binding, int numBinding,
                                         AnmObjChrRes **children, int numChildren) {
    AnmObjChr_Construct(self, heap, binding, numBinding);
    *(const void *const **)self = nw4r_g3d_AnmObjChrNode_vtable;
    self->numChildren = numChildren;
    self->children = children;
    for (int i = 0; i < self->numChildren; i++) {
        self->children[i] = NULL;
    }
}

static inline AnmObjChrBlend *AnmObjChrBlend_Construct(AnmObjChrBlend *self, MEMAllocator *heap, u16 *binding, int numBinding,
                                         AnmObjChrRes **children, int numChildren, f32 *weights) {
    if (self != NULL) {
        AnmObjChrNode_Construct(self, heap, binding, numBinding, children, numChildren);
        *(const void *const **)self = nw4r_g3d_AnmObjChrBlend_vtable;
        self->weights = weights;
        for (int i = 0; i < self->numChildren; i++) {
            self->weights[i] = 1.0f;
        }
    }
    return self;
}

/* the object is followed by its tables: the binding of each node, the children and their weights */
extern "C" AnmObjChrBlend *nw4r_g3d_AnmObjChrBlend_Construct(MEMAllocator *allocator, u32 *sizeOut, ResMdl mdl, int numChildren) {
    if (!mdl.IsValid()) {
        return NULL;
    }

    int numBinding = GetResNodeNumEntries__Q34nw4r3g3d6ResMdlCFv(&mdl);
    u32 bindingSize = numBinding * sizeof(u16);
    u32 childrenSize = numChildren * sizeof(AnmObjChrRes *);
    u32 weightsSize = numChildren * sizeof(f32);
    u32 bindingOffset = RoundUp4(sizeof(AnmObjChrBlend));
    u32 childrenOffset = RoundUp4(bindingOffset + bindingSize);
    u32 weightsOffset = RoundUp4(childrenOffset + childrenSize);
    u32 size = RoundUp4(weightsOffset + weightsSize);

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
    return AnmObjChrBlend_Construct((AnmObjChrBlend *)block, allocator, (u16 *)(block + bindingOffset), numBinding,
                                         (AnmObjChrRes **)(block + childrenOffset), numChildren, (f32 *)(block + weightsOffset));
}

#pragma cplusplus reset
