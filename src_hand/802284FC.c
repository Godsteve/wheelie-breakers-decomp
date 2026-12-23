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
