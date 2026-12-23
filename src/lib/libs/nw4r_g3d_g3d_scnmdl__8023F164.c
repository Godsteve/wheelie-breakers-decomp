/* lib/libs/nw4r_g3d_g3d_scnmdl__8023F164.c: G3dProc__Q34nw4r3g3d6ScnMdlFUlUlPv. Belongs to lib/libs/nw4r_g3d_g3d_scnmdl.c, kept apart because its declarations differ from its neighbours'. */
/* 8023F164 size 0x4B4 likely: vtable 802A4238, per-material copied buffers */
#include "wb/libs.h"

s32 nw4r_g3d_ScnMdlSimple_GetViewNrmMtxArray(void *arg0);
/* wb-flags: -lang=c++ -inline auto -ipa file -Cpp_exceptions off -fp_contract off -use_lmw_stmw off -DREVOLUTION -DNDEBUG -DNW4R_BIG_ENDIAN -DNW4R_PRODUCT -DRP_PRODUCT -DNW4R_VERSION=20070608 -DBUILD_VERSION=1 -DVERSION_RSPE01_01 -i . -i include/wb/nw4r_game -i libs/ogws/include -i libs/ogws/include/MSL -i libs/ogws/include/MSL/internal -i libs/ogws/include/nw4r */
#include "wb/ogws_g3d.h"

/* Based on nw4r/g3d/g3d_scnmdl.cpp of doldecomp/ogws (CC0), changed to what this game does. */

extern "C" {
nw4r::math::MTX33* nw4r_g3d_ScnMdlSimple_GetViewNrmMtxArray(nw4r::g3d::ScnMdlSimple* self);
nw4r::math::MTX34* nw4r_g3d_ScnMdlSimple_GetViewTexMtxArray(nw4r::g3d::ScnMdlSimple* self);
}

namespace nw4r {
namespace g3d {

/* Copies the visibility of the nodes from the model file into the model's own table. */
inline void ScnMdl::CleanVisBuffer() {
    ResMdl mdl = GetResMdl();
    u32 nodeNum = mdl.GetResNodeNumEntries();

    if (mReplacement.visArray != NULL) {
        for (u32 i = 0; i < nodeNum; i++) {
            if (mdl.GetResNode(i).IsVisible()) {
                mReplacement.visArray[i] = true;
            } else {
                mReplacement.visArray[i] = false;
            }
        }
    }

    mFlagVisBuffer &= ~VISBUFFER_DIRTY;
}

/* Matrices and visibility. The visibility of the nodes is written into the model's own table if there is one. */
inline void ScnMdl::ScnMdl_G3DPROC_CALC_WORLD(u32 param, const math::MTX34* parent) {
    ScnMdlSmpl_CalcPosture(param, parent);

    if (IsVisBufferRefreshNeeded() && IsVisBufferDirty()) {
        CleanVisBuffer();
    }

    if (GetAnmObjVis() != NULL) {
        if (mReplacement.visArray != NULL) {
            ApplyVisAnmResult(mReplacement.visArray, GetResMdl(),
                              GetAnmObjVis());
            VisBufferDirty();
        } else {
            ApplyVisAnmResult(GetResMdl(), GetAnmObjVis());
        }
    }

    CheckCallback_CALC_WORLD(CALLBACK_TIMING_C, param,
                             const_cast<math::MTX34*>(parent));
}

/* Draws the solid shapes. info may carry another drawing mode than the model's own. */
inline void ScnMdl::ScnMdl_G3DPROC_DRAW_OPA(u32 param, void* info) {
    CheckCallback_DRAW_OPA(CALLBACK_TIMING_A, param, info);

    u32 drawMode = info != NULL ? *static_cast<u32*>(info) : GetDrawMode();

    DrawResMdlDirectly(GetResMdl(), static_cast<const ScnMdlSimple*>(this)->GetViewPosMtxArray(), nw4r_g3d_ScnMdlSimple_GetViewNrmMtxArray(this),
                       nw4r_g3d_ScnMdlSimple_GetViewTexMtxArray(this), GetByteCodeDrawOpa(), NULL,
                       &mReplacement, drawMode);

    CheckCallback_DRAW_OPA(CALLBACK_TIMING_C, param, info);
}

/* Draws the see-through shapes. */
inline void ScnMdl::ScnMdl_G3DPROC_DRAW_XLU(u32 param, void* info) {
    CheckCallback_DRAW_XLU(CALLBACK_TIMING_A, param, info);

    u32 drawMode = info != NULL ? *static_cast<u32*>(info) : GetDrawMode();

    DrawResMdlDirectly(GetResMdl(), static_cast<const ScnMdlSimple*>(this)->GetViewPosMtxArray(), nw4r_g3d_ScnMdlSimple_GetViewNrmMtxArray(this),
                       nw4r_g3d_ScnMdlSimple_GetViewTexMtxArray(this), NULL, GetByteCodeDrawXlu(),
                       &mReplacement, drawMode);

    CheckCallback_DRAW_XLU(CALLBACK_TIMING_C, param, info);
}

/* Calculates the vertices of a shape animation. */
inline void ScnMdl::ScnMdl_G3DPROC_CALC_VTX(u32 param, void* info) {
    if (GetAnmObjShp() == NULL) {
        return;
    }

    CalcVtx(GetResMdl(), GetAnmObjShp(), mReplacement.vtxPosTable,
            mReplacement.vtxNrmTable, mReplacement.vtxClrTable);
}

/* Every object of the scene is told what to do through this one function: task is the step of the frame (calculate,
 * draw, move the animations on ...). Steps that are switched off for this object are skipped. */
void ScnMdl::G3dProc(u32 task, u32 param, void* info) {
    if (IsG3dProcDisabled(task)) {
        return;
    }

    switch (task) {
    case G3DPROC_GATHER_SCNOBJ:
        ScnMdlSmpl_G3DPROC_GATHER_SCNOBJ(param,
                                         static_cast<IScnObjGather*>(info));
        break;

    case G3DPROC_CALC_WORLD:
        ScnMdl_G3DPROC_CALC_WORLD(param, static_cast<math::MTX34*>(info));
        break;

    case G3DPROC_CALC_MAT:
        ScnMdl_G3DPROC_CALC_MAT(param, info);
        break;

    case G3DPROC_CALC_VIEW:
        ScnMdlSmpl_G3DPROC_CALC_VIEW(param, static_cast<math::MTX34*>(info));
        break;

    case G3DPROC_DRAW_OPA:
        ScnMdl_G3DPROC_DRAW_OPA(param, info);
        break;

    case G3DPROC_DRAW_XLU:
        ScnMdl_G3DPROC_DRAW_XLU(param, info);
        break;

    case G3DPROC_UPDATEFRAME:
        ScnMdlSmpl_G3DPROC_UPDATEFRAME(param, info);

        if (mpAnmObjShp != NULL) {
            mpAnmObjShp->UpdateFrame();
        }
        break;

    case G3DPROC_CHILD_DETACHED:
        RemoveAnmObj(static_cast<AnmObj*>(info));
        break;

    case G3DPROC_CALC_VTX:
        ScnMdl_G3DPROC_CALC_VTX(param, info);
        break;

    default:
        DefG3dProcScnLeaf(task, param, info);
        break;
    }
}

} // namespace g3d
} // namespace nw4r
