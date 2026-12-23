/* lib/libs/nw4r_g3d_g3d_anmclr_part3__80225970.c: Construct__Q34nw4r3g3d15AnmObjMatClrResFP12MEMAllocatorPUlQ34nw4r3g3d9ResAnmClrQ34nw4r3g3d6ResMdlb. Belongs to lib/libs/nw4r_g3d_g3d_anmclr_part3.c, kept apart because its declarations differ from its neighbours'. */
/* 80225970 size 0x1F0 likely: allocates and builds an AnmObjMatClrRes */
#include "wb/libs.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

#pragma use_lmw_stmw off

typedef f32 (*PlayPolicy)(f32 start, f32 end, f32 frame);

/* the part of the colour animation file that is needed here */
struct ResAnmClrInfo {
    u8 unk00[0x20];
    /* 0x20 */ u16 numFrame;
    /* 0x22 */ u16 numMaterial;
    /* 0x24 */ u32 policy;                      /* what happens at the end: stop or start again */
};

/* animation of one material at one time */
namespace nw4r {
namespace g3d {
struct ClrAnmResult { /* size 0x5C */
    u8 unk00[0x5C];
};
}
}

extern "C" {
extern const void *const __vt__Q34nw4r3g3d12AnmObjMatClr[];
extern const void *const nw4r_g3d_AnmObjMatClrRes_vtable[];
f32 PlayPolicy_Onetime__Q24nw4r3g3dFfff(f32 start, f32 end, f32 frame);
f32 PlayPolicy_Loop__Q24nw4r3g3dFfff(f32 start, f32 end, f32 frame);
u32 GetResMatNumEntries__Q34nw4r3g3d6ResMdlCFv(const ResMdl *self);
void *MEMAllocFromAllocator(MEMAllocator *allocator, u32 size);
}

struct ResAnmClrHandle;
extern "C" void GetAnmResult__Q34nw4r3g3d9ResAnmClrCFPQ34nw4r3g3d12ClrAnmResultUlf(const ResAnmClrHandle *self, ClrAnmResult *result, u32 id, f32 frame);

struct ResAnmClrHandle {
    int GetNumFrame() const { return info->numFrame; }
    int GetNumMaterial() const { return info->numMaterial; }
    u32 GetPolicy() const { return info->policy; }

    const ResAnmClrInfo *info;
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

struct AnmObjMatClrBuilder : public ObjectBuilder {
    AnmObjMatClrBuilder(MEMAllocator *allocator, u16 *bindingTable, int numEntries)
        : ObjectBuilder(allocator, NULL) {
        vtable = __vt__Q34nw4r3g3d12AnmObjMatClr;
        numBinding = numEntries;
        binding = bindingTable;
        ((AnmObjMatClr *)this)->Release();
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

struct AnmObjMatClrResBuilder : public AnmObjMatClrBuilder, public FrameCtrlBuilder {
    AnmObjMatClrResBuilder(MEMAllocator *allocator, ResAnmClrHandle res, u16 *bindingTable, int numEntries, ClrAnmResult *cache)
        : AnmObjMatClrBuilder(allocator, bindingTable, numEntries),
          FrameCtrlBuilder(0.0f, res.GetNumFrame(), GetPlayPolicy(res.GetPolicy())) {
        vtable = nw4r_g3d_AnmObjMatClrRes_vtable;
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
                GetAnmResult__Q34nw4r3g3d9ResAnmClrCFPQ34nw4r3g3d12ClrAnmResultUlf(&resource, &resultCache[id], id, now);
            }
        }
    }

    /* 0x2C */ ResAnmClrHandle resource;
    /* 0x30 */ ClrAnmResult *resultCache;         /* saves work when a frame is asked for more than once */
};

/* Creates the object that plays colour animation on a model. Everything is one block of memory: the object, the results
 * of all animated materials if "cache" is set, and the table that gives each material of the model its animation.
 * The size is reported even without an allocator, so that the caller can ask for it first. */
extern "C" AnmObjMatClrRes *Construct__Q34nw4r3g3d15AnmObjMatClrResFP12MEMAllocatorPUlQ34nw4r3g3d9ResAnmClrQ34nw4r3g3d6ResMdlb(
    MEMAllocator *allocator, u32 *sizeOut, ResAnmClrHandle res, ResMdl mdl, bool cache) {
    if (res.info == NULL || !mdl.IsValid()) {
        return NULL;
    }

    int numAnimated = res.GetNumMaterial();
    int numBinding = GetResMatNumEntries__Q34nw4r3g3d6ResMdlCFv(&mdl);
    int numResults = cache ? numAnimated : 0;
    u32 bindingSize = numBinding * sizeof(u16);
    u32 cacheSize = numResults * sizeof(ClrAnmResult);
    u32 size = sizeof(AnmObjMatClrResBuilder) + cacheSize + bindingSize;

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

    ClrAnmResult *resultCache = cache ? (ClrAnmResult *)(block + sizeof(AnmObjMatClrResBuilder)) : NULL;
    u16 *binding = (u16 *)(cacheSize + (block + sizeof(AnmObjMatClrResBuilder)));
    return (AnmObjMatClrRes *)new (block) AnmObjMatClrResBuilder(allocator, res, binding, numBinding, resultCache);
}

#pragma cplusplus reset
