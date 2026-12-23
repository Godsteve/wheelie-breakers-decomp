/* lib/libs/nw4r_g3d_g3d_anmshp__8022B224.c: Construct__Q34nw4r3g3d12AnmObjShpResFP12MEMAllocatorPUlQ34nw4r3g3d9ResAnmShpQ34nw4r3g3d6ResMdlb. Belongs to lib/libs/nw4r_g3d_g3d_anmshp.c, kept apart because its declarations differ from its neighbours'. */
/* 8022B224 size 0x240 likely: allocates and builds an AnmObjShpRes */
#include "wb/libs.h"

/* wb-flags: -lang=c++ -inline auto -ipa file -Cpp_exceptions off -fp_contract off -use_lmw_stmw off -DREVOLUTION -DNDEBUG -DNW4R_BIG_ENDIAN -DNW4R_PRODUCT -DRP_PRODUCT -DNW4R_VERSION=20070608 -DBUILD_VERSION=1 -DVERSION_RSPE01_01 -i . -i include/wb/nw4r_game -i libs/ogws/include -i libs/ogws/include/MSL -i libs/ogws/include/MSL/internal -i libs/ogws/include/nw4r */
#include "wb/ogws_g3d.h"

/* Based on nw4r/g3d/g3d_anmshp.cpp of doldecomp/ogws (CC0), changed to what this game does. */

/* the tables of virtual functions of AnmObjShp and AnmObjShpRes, which other files share */
extern "C" const void* const lbl_802A3FF8[];
extern "C" const void* const nw4r_g3d_AnmObjShpRes_vtable[];

namespace nw4r {
namespace g3d {

/* The two classes as plain memory. They stand in for AnmObjShp and AnmObjShpRes while the object is being built, because
 * the constructors have to point it to the tables above. */
struct ShpPlayerBase {
    const void* const* functions;   // at 0x0, the table of virtual functions
    G3dObj* parent;                 // at 0x4
    MEMAllocator* heap;             // at 0x8
    u32 flags;                      // at 0xC
    int numBinding;                 // at 0x10
    u16* binding;                   // at 0x14

    ShpPlayerBase(MEMAllocator* allocator, u16* bindingBuf, int bindNum) {
        parent = NULL;
        heap = allocator;
        flags = 0;
        functions = lbl_802A3FF8;
        numBinding = bindNum;
        binding = bindingBuf;

        /* empties the binding table */
        reinterpret_cast<AnmObjShp*>(this)->Release();
    }
};

struct ShpPlayer : ShpPlayerBase, FrameCtrl {
    ResAnmShp shape;                // at 0x2C
    ShpAnmVtxSet* vtxSets;          // at 0x30
    ShpAnmResult* results;          // at 0x34

    ShpPlayer(MEMAllocator* allocator, ResAnmShp shp, u16* bindingBuf, ShpAnmVtxSet* vtxSetBuf, int bindNum,
              ShpAnmResult* cacheBuf)
        : ShpPlayerBase(allocator, bindingBuf, bindNum),
          FrameCtrl(0.0f, shp.GetNumFrame(), GetAnmPlayPolicy(shp.GetAnmPolicy())),
          shape(NULL) {
        functions = nw4r_g3d_AnmObjShpRes_vtable;
        shape = shp;
        vtxSets = vtxSetBuf;
        results = cacheBuf;

        if (results != NULL) {
            UpdateCache();
        }
    }

    /* Works out the first frame beforehand, for every vertex group that the animation moves. */
    void UpdateCache() {
        f32 frame = GetFrm();

        for (u32 i = 0; i < numBinding; i++) {
            u16 bind = binding[i];

            if (!(bind & NOT_BOUND)) {
                u32 id = bind & ID_MASK;
                shape.GetAnmResult(&results[id], id, frame, vtxSets);
            }
        }
    }

    enum Binding {
        ID_MASK = (1 << 14) - 1,
        NOT_BOUND = 1 << 15
    };
};

/* Creates the player for a shape animation, which moves the vertices of a model from one form to another.
 *
 * The object and its three tables share one block of memory:
 *     object | binding table (one entry per vertex group) | vertex groups by name | stored results (optional)
 * With a NULL allocator nothing is created; the caller only learns the size through outSize. */
AnmObjShpRes* AnmObjShpRes::Construct(MEMAllocator* allocator, u32* outSize, ResAnmShp shp, ResMdl mdl, bool cache) {
    if (!shp.IsValid() || !mdl.IsValid()) {
        return NULL;
    }

    int animNum = shp.GetShapeAnmNumEntries();
    int vtxNum = mdl.GetResVtxPosNumEntries();
    int bindNum = vtxNum;
    int vtxSetNum = shp.GetNumVtxNames();
    int cacheNum = cache ? animNum : 0;

    u32 bindSize = bindNum * sizeof(u16);
    u32 vtxSetSize = vtxSetNum * sizeof(ShpAnmVtxSet);
    u32 cacheSize = cacheNum * sizeof(ShpAnmResult);

    u32 bindOfs = ut::RoundUp(sizeof(AnmObjShpRes), 2);
    u32 vtxSetOfs = ut::RoundUp(bindOfs + bindSize, 4);
    u32 cacheOfs = ut::RoundUp(vtxSetOfs + vtxSetSize, 4);

    u32 size = ut::RoundUp(cacheOfs + cacheSize, 4);
    if (outSize != NULL) {
        *outSize = size;
    }
    if (allocator == NULL) {
        return NULL;
    }

    u8* buffer = reinterpret_cast<u8*>(Alloc(allocator, size));
    if (buffer == NULL) {
        return NULL;
    }

    u16* const bindingBuf = reinterpret_cast<u16*>(buffer + bindOfs);
    ShpAnmVtxSet* const vtxSetBuf = reinterpret_cast<ShpAnmVtxSet*>(buffer + vtxSetOfs);
    ShpAnmResult* const cacheBuf = reinterpret_cast<ShpAnmResult*>(buffer + cacheOfs);

    /* The object is built inside the block that was just allocated. */
    return reinterpret_cast<AnmObjShpRes*>(new (buffer) ShpPlayer(allocator, shp, bindingBuf, vtxSetBuf, bindNum,
                                                                 cacheSize != 0 ? cacheBuf : NULL));
}

} // namespace g3d
} // namespace nw4r
