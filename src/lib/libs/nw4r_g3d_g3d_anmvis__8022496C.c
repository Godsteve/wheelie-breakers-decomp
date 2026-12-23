/* lib/libs/nw4r_g3d_g3d_anmvis__8022496C.c: Construct__Q34nw4r3g3d12AnmObjVisResFP12MEMAllocatorPUlQ34nw4r3g3d9ResAnmVisQ34nw4r3g3d6ResMdl. Belongs to lib/libs/nw4r_g3d_g3d_anmvis.c, kept apart because its declarations differ from its neighbours'. */
/* 8022496C size 0x150 likely: allocates and builds an AnmObjVisRes */
#include "wb/libs.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

#pragma use_lmw_stmw off

typedef f32 (*PlayPolicy)(f32 start, f32 end, f32 frame);

/* the part of the visibility animation file that is needed here */
struct ResAnmVisInfo {
    u8 unk00[0x20];
    /* 0x20 */ u16 numFrame;
    /* 0x22 */ u16 numNode;
    /* 0x24 */ u32 policy;                      /* what happens at the end: stop or start again */
};

extern "C" {
extern const void *const __vt__Q34nw4r3g3d9AnmObjVis[];
extern const void *const nw4r_g3d_AnmObjVisRes_vtable[];
f32 PlayPolicy_Onetime__Q24nw4r3g3dFfff(f32 start, f32 end, f32 frame);
f32 PlayPolicy_Loop__Q24nw4r3g3dFfff(f32 start, f32 end, f32 frame);
u32 GetResNodeNumEntries__Q34nw4r3g3d6ResMdlCFv(const ResMdl *self);
void *MEMAllocFromAllocator(MEMAllocator *allocator, u32 size);
}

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

struct AnmObjVisBuilder : public ObjectBuilder {
    AnmObjVisBuilder(MEMAllocator *allocator, u16 *bindingTable, int numEntries)
        : ObjectBuilder(allocator, NULL) {
        vtable = __vt__Q34nw4r3g3d9AnmObjVis;
        numBinding = numEntries;
        binding = bindingTable;
        ((AnmObjVis *)this)->Release();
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

struct ResAnmVisHandle {
    ResAnmVisHandle(const ResAnmVis &res) : info((const ResAnmVisInfo *)res.ptr()) {}
    int GetNumFrame() const { return info->numFrame; }
    u32 GetPolicy() const { return info->policy; }

    const ResAnmVisInfo *info;
};

struct AnmObjVisResBuilder : public AnmObjVisBuilder, public FrameCtrlBuilder {
    AnmObjVisResBuilder(MEMAllocator *allocator, ResAnmVisHandle res, u16 *bindingTable, int numEntries)
        : AnmObjVisBuilder(allocator, bindingTable, numEntries),
          FrameCtrlBuilder(0.0f, res.GetNumFrame(), GetPlayPolicy(res.GetPolicy())) {
        vtable = nw4r_g3d_AnmObjVisRes_vtable;
        resource = res.info;
    }
    static void *operator new(unsigned long, void *place) { return place; }

    /* 0x2C */ const ResAnmVisInfo *resource;
};

/* Creates the object that shows and hides the bones of a model over time. It is followed by a table that gives each
 * bone of the model its animation. The size is reported even without an allocator, so that the caller can ask for
 * it first. */
extern "C" AnmObjVisRes *Construct__Q34nw4r3g3d12AnmObjVisResFP12MEMAllocatorPUlQ34nw4r3g3d9ResAnmVisQ34nw4r3g3d6ResMdl(
    MEMAllocator *allocator, u32 *sizeOut, ResAnmVisHandle res, ResMdl mdl) {
    if (res.info == NULL || !mdl.IsValid()) {
        return NULL;
    }

    int numBinding = GetResNodeNumEntries__Q34nw4r3g3d6ResMdlCFv(&mdl);
    u32 bindingSize = numBinding * sizeof(u16);
    u32 size = bindingSize + sizeof(AnmObjVisRes);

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

    u16 *binding = (u16 *)(block + sizeof(AnmObjVisRes));
    return (AnmObjVisRes *)new (block) AnmObjVisResBuilder(allocator, res, binding, numBinding);
}

#pragma cplusplus reset
