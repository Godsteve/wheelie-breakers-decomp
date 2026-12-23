/* lib/libs/nw4r_g3d_g3d_anmclr_part2__8022578C.c: Construct__Q34nw4r3g3d20AnmObjMatClrOverrideFP12MEMAllocatorPUlQ34nw4r3g3d6ResMdli. Belongs to lib/libs/nw4r_g3d_g3d_anmclr_part2.c, kept apart because its declarations differ from its neighbours'. */
/* 8022578C size 0x134 likely: allocates and builds an AnmObjMatClrOverride */
#include "wb/libs.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

#pragma use_lmw_stmw off

extern "C" {
extern const void *const __vt__Q34nw4r3g3d12AnmObjMatClr[];
extern const void *const nw4r_g3d_AnmObjMatClrNode_vtable[];
extern const void *const nw4r_g3d_AnmObjMatClrOverride_vtable[];
u32 GetResMatNumEntries__Q34nw4r3g3d6ResMdlCFv(const ResMdl *self);
void *MEMAllocFromAllocator(MEMAllocator *allocator, u32 size);
}

static inline u32 RoundUp4(u32 size) {
    return (size + 3) & ~3;
}

/* the constructors of the three classes, from the base class down */
static inline void AnmObjMatClr_Construct(AnmObjMatClr *self, MEMAllocator *heap, u16 *binding, int numBinding) {
    self->parent = NULL;
    self->heap = heap;
    self->flags = 0;
    *(const void *const **)self = __vt__Q34nw4r3g3d12AnmObjMatClr;
    self->numBinding = numBinding;
    self->binding = binding;
    self->Release();
}

static inline void AnmObjMatClrNode_Construct(AnmObjMatClrNode *self, MEMAllocator *heap, u16 *binding, int numBinding,
                                              AnmObjMatClrRes **children, int numChildren) {
    AnmObjMatClr_Construct(self, heap, binding, numBinding);
    *(const void *const **)self = nw4r_g3d_AnmObjMatClrNode_vtable;
    self->numChildren = numChildren;
    self->children = children;
    for (int i = 0; i < self->numChildren; i++) {
        self->children[i] = NULL;
    }
}

static inline AnmObjMatClrOverride *AnmObjMatClrOverride_Construct(AnmObjMatClrOverride *self, MEMAllocator *heap,
                                                                   u16 *binding, int numBinding,
                                                                   AnmObjMatClrRes **children, int numChildren) {
    if (self != NULL) {
        AnmObjMatClrNode_Construct(self, heap, binding, numBinding, children, numChildren);
        *(const void *const **)self = nw4r_g3d_AnmObjMatClrOverride_vtable;
    }
    return self;
}

/* Creates the object that lets several colour animations run on one model; where two change the same material, the
 * later one wins. The object is followed by its tables: the binding of each material and the list of children.
 * The size is reported even without an allocator, so that the caller can ask for it first. */
extern "C" AnmObjMatClrOverride *Construct__Q34nw4r3g3d20AnmObjMatClrOverrideFP12MEMAllocatorPUlQ34nw4r3g3d6ResMdli(
    MEMAllocator *allocator, u32 *sizeOut, ResMdl mdl, int numChildren) {
    if (!mdl.IsValid()) {
        return NULL;
    }

    int numBinding = GetResMatNumEntries__Q34nw4r3g3d6ResMdlCFv(&mdl);
    u32 bindingSize = numBinding * sizeof(u16);
    u32 childrenSize = numChildren * sizeof(AnmObjMatClrRes *);
    u32 bindingOffset = RoundUp4(sizeof(AnmObjMatClrOverride));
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
    return AnmObjMatClrOverride_Construct((AnmObjMatClrOverride *)block, allocator, (u16 *)(block + bindingOffset),
                                          numBinding, (AnmObjMatClrRes **)(block + childrenOffset), numChildren);
}

#pragma cplusplus reset
