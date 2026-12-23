/* lib/libs/nw4r_g3d_g3d_scnmdlsmpl_3__8023D734.c: __ct__Q34nw4r3g3d12ScnMdlSimpleFP12MEMAllocatorQ34nw4r3g3d6ResMdlPQ34nw4r4math5MTX34PUlPQ34nw4r4math5MTX34PQ34nw4r4math5MTX33PQ34nw4r4math5MTX34ii. Belongs to lib/libs/nw4r_g3d_g3d_scnmdlsmpl_3.c, kept apart because its declarations differ from its neighbours'. */
/* 8023D734 size 0x218 likely: vtable 802A41F0, object order */
#include "wb/libs.h"

/* wb-flags: -lang=c++ -inline auto -ipa file -Cpp_exceptions off -fp_contract off -use_lmw_stmw off -DREVOLUTION -DNDEBUG -DNW4R_BIG_ENDIAN -DNW4R_PRODUCT -DRP_PRODUCT -DNW4R_VERSION=20070608 -DBUILD_VERSION=1 -DVERSION_RSPE01_01 -i . -i include/wb/nw4r_game -i libs/ogws/include -i libs/ogws/include/MSL -i libs/ogws/include/MSL/internal -i libs/ogws/include/nw4r */
#include "wb/ogws_g3d.h"

/* Based on nw4r/g3d/g3d_scnmdlsmpl.cpp of doldecomp/ogws (CC0), changed to what this game does. */

extern "C" bool nw4r_g3d_ScnObj_SetBoundingVolume(nw4r::g3d::ScnObj* self, int type, const nw4r::math::AABB* box);

namespace nw4r {
namespace g3d {

/* Constructor of the plain scene model: a model with matrices for each frame in work, but without its own copies
 * of materials. All tables are allocated by the caller. */
ScnMdlSimple::ScnMdlSimple(MEMAllocator* allocator, ResMdl mdl,
                           math::MTX34* worldMtxArray,
                           u32* worldMtxAttribArray,
                           math::MTX34* viewPosMtxArray,
                           math::MTX33* viewNrmMtxArray,
                           math::MTX34* viewTexMtxArray, int numView,
                           int numViewMtx)
    : ScnLeaf(allocator),
      mResMdl(mdl),
      mpWorldMtxArray(worldMtxArray),
      mpWorldMtxAttribArray(worldMtxAttribArray),
      mpViewPosMtxArray(viewPosMtxArray),
      mpViewNrmMtxArray(viewNrmMtxArray),
      mpViewTexMtxArray(viewTexMtxArray),
      mNumView(numView),
      mCurView(0),
      mNumViewMtx(numViewMtx),
      mFlagScnMdlSimple(0),
      mpByteCodeCalc(mdl.GetResByteCode("NodeTree")),
      mpByteCodeMix(mdl.GetResByteCode("NodeMix")),
      mpByteCodeDrawOpa(mdl.GetResByteCode("DrawOpa")),
      mpByteCodeDrawXlu(mdl.GetResByteCode("DrawXlu")),
      mDrawMode(RESMDL_DRAWMODE_DEFAULT),
      mpCalcWorldCallback(NULL),
      mCwcbTiming(0),
      mCwcbDeleteOption(FALSE),
      mCwcbNodeID(0),
      mpAnmObjChr(NULL),
      mpAnmObjVis(NULL),
      mpAnmObjMatClr(NULL),
      mpAnmObjTexPat(NULL),
      mpAnmObjTexSrt(NULL) {

    /* A model without see-through (or without solid) shapes is not even put into that drawing list. */
    if (mpByteCodeDrawOpa != NULL) {
        SetScnObjFlag(SCNOBJFLAG_NOT_GATHER_DRAW_OPA, false);
    } else {
        SetScnObjFlag(SCNOBJFLAG_NOT_GATHER_DRAW_OPA, true);
    }

    if (mpByteCodeDrawXlu != NULL) {
        SetScnObjFlag(SCNOBJFLAG_NOT_GATHER_DRAW_XLU, false);
    } else {
        SetScnObjFlag(SCNOBJFLAG_NOT_GATHER_DRAW_XLU, true);
    }

    /* The graphics processor reads these tables straight from memory. Old cache lines must not be written over
       them later. */
    if (mpViewPosMtxArray != NULL) {
        DC::InvalidateRange(mpViewPosMtxArray,
                            numView *
                                align32(numViewMtx * sizeof(math::MTX34)));
    }

    if (mpViewNrmMtxArray != NULL) {
        DC::InvalidateRange(mpViewNrmMtxArray,
                            numView *
                                align32(numViewMtx * sizeof(math::MTX33)));
    }

    if (mpViewTexMtxArray != NULL) {
        DC::InvalidateRange(mpViewTexMtxArray,
                            numView *
                                align32(numViewMtx * sizeof(math::MTX34)));
    }

    if (mdl.GetResMdlInfo().ref().is_valid_volume) {
        const math::_VEC3& min = mdl.GetResMdlInfo().ref().volume_min;
        const math::_VEC3& max = mdl.GetResMdlInfo().ref().volume_max;

        math::AABB box;
        box.min = static_cast<const math::VEC3&>(min);
        box.max = static_cast<const math::VEC3&>(max);

        nw4r_g3d_ScnObj_SetBoundingVolume(this, BOUNDINGVOLUME_AABB_LOCAL, &box);
    }
}

} // namespace g3d
} // namespace nw4r
