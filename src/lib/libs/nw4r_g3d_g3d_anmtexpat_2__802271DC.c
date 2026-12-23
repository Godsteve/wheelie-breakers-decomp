/* lib/libs/nw4r_g3d_g3d_anmtexpat_2__802271DC.c: Construct__Q34nw4r3g3d15AnmObjTexPatResFP12MEMAllocatorPUlQ34nw4r3g3d12ResAnmTexPatQ34nw4r3g3d6ResMdlb. Belongs to lib/libs/nw4r_g3d_g3d_anmtexpat_2.c, kept apart because its declarations differ from its neighbours'. */
/* 802271DC size 0x1F0 likely: allocates and builds an AnmObjTexPatRes */
#include "wb/libs.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

#pragma use_lmw_stmw off

typedef f32 (*PlayPolicy)(f32 start, f32 end, f32 frame);

/* the part of the texture pattern animation file that is needed here */
struct ResAnmTexPatInfo {
    u8 unk00[0x30];
    /* 0x30 */ u16 numFrame;
    /* 0x32 */ u16 numMaterial;
    u8 unk34[4];
    /* 0x38 */ u32 policy;                      /* what happens at the end: stop or start again */
};

/* animation of one material at one time */
namespace nw4r {
namespace g3d {
struct TexPatAnmResult { /* size 0x44 */
    u8 unk00[0x44];
};
}
}

extern "C" {
extern const void *const __vt__Q34nw4r3g3d12AnmObjTexPat[];
extern const void *const nw4r_g3d_AnmObjTexPatRes_vtable[];
f32 PlayPolicy_Onetime__Q24nw4r3g3dFfff(f32 start, f32 end, f32 frame);
f32 PlayPolicy_Loop__Q24nw4r3g3dFfff(f32 start, f32 end, f32 frame);
u32 GetResMatNumEntries__Q34nw4r3g3d6ResMdlCFv(const ResMdl *self);
void *MEMAllocFromAllocator(MEMAllocator *allocator, u32 size);
}

struct ResAnmTexPatHandle;
extern "C" void GetAnmResult__Q34nw4r3g3d12ResAnmTexPatCFPQ34nw4r3g3d15TexPatAnmResultUlf(const ResAnmTexPatHandle *self, TexPatAnmResult *result, u32 id, f32 frame);

struct ResAnmTexPatHandle {
    int GetNumFrame() const { return info->numFrame; }
    int GetNumMaterial() const { return info->numMaterial; }
    u32 GetPolicy() const { return info->policy; }

    const ResAnmTexPatInfo *info;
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

struct AnmObjTexPatBuilder : public ObjectBuilder {
    AnmObjTexPatBuilder(MEMAllocator *allocator, u16 *bindingTable, int numEntries)
        : ObjectBuilder(allocator, NULL) {
        vtable = __vt__Q34nw4r3g3d12AnmObjTexPat;
        numBinding = numEntries;
        binding = bindingTable;
        ((AnmObjTexPat *)this)->Release();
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

struct AnmObjTexPatResBuilder : public AnmObjTexPatBuilder, public FrameCtrlBuilder {
    AnmObjTexPatResBuilder(MEMAllocator *allocator, ResAnmTexPatHandle res, u16 *bindingTable, int numEntries, TexPatAnmResult *cache)
        : AnmObjTexPatBuilder(allocator, bindingTable, numEntries),
          FrameCtrlBuilder(0.0f, res.GetNumFrame(), GetPlayPolicy(res.GetPolicy())) {
        vtable = nw4r_g3d_AnmObjTexPatRes_vtable;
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
                GetAnmResult__Q34nw4r3g3d12ResAnmTexPatCFPQ34nw4r3g3d15TexPatAnmResultUlf(&resource, &resultCache[id], id, now);
            }
        }
    }

    /* 0x2C */ ResAnmTexPatHandle resource;
    /* 0x30 */ TexPatAnmResult *resultCache;         /* saves work when a frame is asked for more than once */
};

/* Creates the object that plays texture pattern animation on a model. Everything is one block of memory: the object, the results
 * of all animated materials if "cache" is set, and the table that gives each material of the model its animation.
 * The size is reported even without an allocator, so that the caller can ask for it first. */
extern "C" AnmObjTexPatRes *Construct__Q34nw4r3g3d15AnmObjTexPatResFP12MEMAllocatorPUlQ34nw4r3g3d12ResAnmTexPatQ34nw4r3g3d6ResMdlb(
    MEMAllocator *allocator, u32 *sizeOut, ResAnmTexPatHandle res, ResMdl mdl, bool cache) {
    if (res.info == NULL || !mdl.IsValid()) {
        return NULL;
    }

    int numAnimated = res.GetNumMaterial();
    int numBinding = GetResMatNumEntries__Q34nw4r3g3d6ResMdlCFv(&mdl);
    int numResults = cache ? numAnimated : 0;
    u32 bindingSize = numBinding * sizeof(u16);
    u32 cacheSize = numResults * sizeof(TexPatAnmResult);
    u32 size = sizeof(AnmObjTexPatResBuilder) + cacheSize + bindingSize;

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

    TexPatAnmResult *resultCache = cache ? (TexPatAnmResult *)(block + sizeof(AnmObjTexPatResBuilder)) : NULL;
    u16 *binding = (u16 *)(cacheSize + (block + sizeof(AnmObjTexPatResBuilder)));
    return (AnmObjTexPatRes *)new (block) AnmObjTexPatResBuilder(allocator, res, binding, numBinding, resultCache);
}

#pragma cplusplus reset
