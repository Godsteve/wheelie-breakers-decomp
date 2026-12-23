/* lib/libs/nw4r_g3d_g3d_scnmdlsmpl__8023BCE8.c: ScnMdlSmpl_CalcPosture__Q34nw4r3g3d12ScnMdlSimpleFUlPCQ34nw4r4math5MTX34. Belongs to lib/libs/nw4r_g3d_g3d_scnmdlsmpl.c, kept apart because its declarations differ from its neighbours'. */
/* 8023BCE8 size 0x25C likely: CalcWorld and CalcSkinning with locked cache */
#include "wb/libs.h"

/* wb-flags: -lang=c++ -inline auto -ipa file -Cpp_exceptions off -fp_contract off -use_lmw_stmw off -DREVOLUTION -DNDEBUG -DNW4R_BIG_ENDIAN -DNW4R_PRODUCT -DRP_PRODUCT -DNW4R_VERSION=20070608 -DBUILD_VERSION=1 -DVERSION_RSPE01_01 -i . -i include/wb/nw4r_game -i libs/ogws/include -i libs/ogws/include/MSL -i libs/ogws/include/MSL/internal -i libs/ogws/include/nw4r */
#include "wb/ogws_g3d.h"

/* Based on nw4r/g3d/g3d_scnmdlsmpl.cpp of doldecomp/ogws (CC0), changed to what this game does. */

extern "C" void nw4r_ut_LC_StoreData(void* dst, void* src, u32 size);

namespace nw4r {
namespace g3d {

/* Calculates the world matrices of the model and all its nodes for this frame.
 * parent is the matrix of the group the model stands in, param tells whether it can be left out. */
void ScnMdlSimple::ScnMdlSmpl_CalcPosture(u32 param,
                                          const math::MTX34* parent) {
    CheckCallback_CALC_WORLD(CALLBACK_TIMING_A, param,
                             const_cast<math::MTX34*>(parent));

    CalcWorldMtx(parent, &param);

    CheckCallback_CALC_WORLD(CALLBACK_TIMING_B, param,
                             const_cast<math::MTX34*>(parent));

    /* The processor has a small, very fast memory (the "locked cache"). Models of medium size are calculated
       there and copied to main memory in one go. For tiny ones it is not worth it, bigger ones do not fit. */
    u32 mtxNum = GetResMdl().GetResMdlInfo().GetNumPosNrmMtx();
    math::MTX34* worldMtxArray;
    bool locked = false;

    if (mtxNum > MTX_CACHE_MIN && mtxNum < MTX_CACHE_MAX &&
        (locked = ut::LC::Lock()) == true) {

        mFlagScnMdlSimple |= SCNMDLSMPLFLAG_LC_DMA;
        DC::InvalidateRange(GetWldMtxArray(), mtxNum * sizeof(math::MTX34));
        worldMtxArray = static_cast<math::MTX34*>(ut::LC::GetBase());
    } else {
        mFlagScnMdlSimple &= ~SCNMDLSMPLFLAG_LC_DMA;
        worldMtxArray = GetWldMtxArray();
    }

    ScaleProperty property = GetScaleProperty();
    u32 rootAttr = detail::WorldMtxAttr::GetRootMtxAttr();

    u32 ignoreTrans;
    GetScnObjOption(OPTID_IGNORE_ANMCHR_TRANS, &ignoreTrans);

    /* Tell the calculation what it may take for granted about the matrix of the whole model. */
    if (property == UNIFORM_SCALED) {
        rootAttr = detail::WorldMtxAttr::AnmNotScaleOne(rootAttr);
    } else if (property == NONUNIFORM_SCALED) {
        rootAttr = detail::WorldMtxAttr::AnmNotScaleUniform(rootAttr);
    }

    if (ignoreTrans) {
        rootAttr = detail::WorldMtxAttr::AnmIgnoreTrans(rootAttr);
    }

    if (GetScnMdlCallback() != NULL) {
        FuncObjCalcWorld funcObj(GetScnMdlCallback(), GetScnMdlCallbackTiming(),
                                 GetScnMdlCallbackNodeID());

        CalcWorld(worldMtxArray, GetWldMtxAttribArray(), GetByteCodeCalc(),
                  GetMtxPtr(MTX_WORLD), GetResMdl(), GetAnmObjChr(), &funcObj,
                  rootAttr);
    } else {
        CalcWorld(worldMtxArray, GetWldMtxAttribArray(), GetByteCodeCalc(),
                  GetMtxPtr(MTX_WORLD), GetResMdl(), GetAnmObjChr(), NULL,
                  rootAttr);
    }

    /* Vertices that hang on several bones use a weighted mix of matrices. */
    if (GetByteCodeMix() != NULL) {
        CalcSkinning(worldMtxArray, GetWldMtxAttribArray(), GetResMdl(),
                     GetByteCodeMix());
    }

    if (locked) {
        nw4r_ut_LC_StoreData(GetWldMtxArray(), ut::LC::GetBase(),
                          mtxNum * sizeof(math::MTX34));

        ut::LC::Unlock();
    }
}

} // namespace g3d
} // namespace nw4r
