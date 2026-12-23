/* lib/libs/nw4r_g3d_g3d_draw__80233A74.c: GetIndMtxOp__Q34nw4r3g3d6detailFQ34nw4r3g3d6ResMatQ34nw4r3g3d7ResNodeQ34nw4r3g3d6ResShp. Belongs to lib/libs/nw4r_g3d_g3d_draw.c, kept apart because its declarations differ from its neighbours'. */
/* 80233A74 size 0x51C guess: uses ResMatMisc GetIndirectTexMtxCalcMethod */
#include "wb/libs.h"

/* wb-flags: -lang=c++ -inline auto -ipa file -Cpp_exceptions off -fp_contract off -use_lmw_stmw off -DREVOLUTION -DNDEBUG -DNW4R_BIG_ENDIAN -DNW4R_PRODUCT -DRP_PRODUCT -DNW4R_VERSION=20070608 -DBUILD_VERSION=1 -DVERSION_RSPE01_01 -i . -i include/wb/nw4r_game -i libs/ogws/include -i libs/ogws/include/MSL -i libs/ogws/include/MSL/internal -i libs/ogws/include/nw4r */
#include "wb/ogws_g3d.h"

/* Based on nw4r/g3d/g3d_draw.cpp of doldecomp/ogws (CC0), changed to what this game does. */

namespace nw4r {
namespace g3d {
namespace detail {

/* Prepares the matrices for indirect textures ("normal effects": bump mapping and refraction) of one shape.
 *
 * Up to three indirect matrices are filled from the normal matrix of the shape and the direction of a light.
 * Returns the operation that loads them into the graphics processor, or NULL when the material has none. */
G3DState::IndMtxOp* GetIndMtxOp(ResMat mat, ResNode node, ResShp shp) {
    if (!mat.IsValid() || !shp.IsValid()) {
        return NULL;
    }

    ResMatMisc misc = mat.GetResMatMisc();

    ResMatMiscData::IndirectMethod method[GX_ITM_2 - GX_ITM_0 + 1];
    s8 lightRef[GX_ITM_2 - GX_ITM_0 + 1];

    misc.GetIndirectTexMtxCalcMethod(GX_ITM_0, &method[GX_ITM_0 - 1],
                                     &lightRef[GX_ITM_0 - 1]);

    misc.GetIndirectTexMtxCalcMethod(GX_ITM_1, &method[GX_ITM_1 - 1],
                                     &lightRef[GX_ITM_1 - 1]);

    misc.GetIndirectTexMtxCalcMethod(GX_ITM_2, &method[GX_ITM_2 - 1],
                                     &lightRef[GX_ITM_2 - 1]);

    /* WARP is the plain distortion with a fixed matrix; nothing has to be calculated for it. */
    if (method[GX_ITM_0 - 1] == ResMatMiscData::WARP &&
        method[GX_ITM_1 - 1] == ResMatMiscData::WARP &&
        method[GX_ITM_2 - 1] == ResMatMiscData::WARP) {
        return NULL;
    }

    bool nrmMtxInit = false;
    math::MTX34 nrmMtx;

    u32 i;

    G3DState::IndMtxOp& op = *G3DState::GetIndMtxOp();
    op.Reset();

    for (i = 0; i < GX_ITM_2 - GX_ITM_0 + 1; i++) {
        GXIndTexMtxID id = static_cast<GXIndTexMtxID>(i + 1);

        if (method[i] == ResMatMiscData::WARP) {
            continue;
        }

        /* All matrices need the same normal matrix, which is made once, for the first of them. */
        if (!nrmMtxInit) {
            nrmMtxInit = true;

            if (shp.ptr()->curMtxIdx >= 0) {
                if (shp.ptr()->curMtxIdx == node.GetMtxID()) {
                    /* The shape hangs on its own node: its normal matrix is already there. */
                    const math::MTX33* viewNrm =
                        G3DState::GetViewNrmMtxPtr(shp.ptr()->curMtxIdx);

                    nrmMtx._00 = viewNrm->_00;
                    nrmMtx._01 = viewNrm->_01;
                    nrmMtx._02 = viewNrm->_02;

                    nrmMtx._10 = viewNrm->_10;
                    nrmMtx._11 = viewNrm->_11;
                    nrmMtx._12 = viewNrm->_12;

                    nrmMtx._20 = viewNrm->_20;
                    nrmMtx._21 = viewNrm->_21;
                    nrmMtx._22 = viewNrm->_22;
                } else {
                    /* The shape uses the matrix of another node. Its vertices are given relative to that one,
                       so the way from there to this node is put in front. */
                    ResMdl mdl = mat.GetParent();

                    int shpNodeID = mdl.GetResMdlInfo().GetNodeIDFromMtxID(
                        shp.ptr()->curMtxIdx);

                    ResNode shpNode = mdl.GetResNode(shpNodeID);

                    math::MTX34Mult(
                        &nrmMtx,
                        static_cast<math::MTX34*>(&shpNode.ref().invModelMtx),
                        static_cast<math::MTX34*>(&node.ref().modelMtx));

                    const math::MTX33* viewNrm =
                        G3DState::GetViewNrmMtxPtr(shp.ptr()->curMtxIdx);

                    math::MTX34 viewNrm34(
                        viewNrm->_00, viewNrm->_01, viewNrm->_02, 0.0f,
                        viewNrm->_10, viewNrm->_11, viewNrm->_12, 0.0f,
                        viewNrm->_20, viewNrm->_21, viewNrm->_22, 0.0f);

                    math::MTX34Mult(&nrmMtx, &viewNrm34, &nrmMtx);
                }

                nrmMtx._03 = nrmMtx._13 = nrmMtx._23 = 0.0f;

                /* Scaled models would make the bumps stronger or weaker, so every column gets length 1. */
                math::VEC3 col0(nrmMtx._00, nrmMtx._10, nrmMtx._20);
                math::VEC3Normalize(&col0, &col0);
                nrmMtx._00 = col0.x;
                nrmMtx._10 = col0.y;
                nrmMtx._20 = col0.z;

                math::VEC3 col1(nrmMtx._01, nrmMtx._11, nrmMtx._21);
                math::VEC3Normalize(&col1, &col1);
                nrmMtx._01 = col1.x;
                nrmMtx._11 = col1.y;
                nrmMtx._21 = col1.z;

                math::VEC3 col2(nrmMtx._02, nrmMtx._12, nrmMtx._22);
                math::VEC3Normalize(&col2, &col2);
                nrmMtx._02 = col2.x;
                nrmMtx._12 = col2.y;
                nrmMtx._22 = col2.z;

            } else {
                /* A shape with several matrices (skinning): the camera has to do. */
                math::MTX34Copy(&nrmMtx, G3DState::GetCameraMtxPtr());
            }
        }

        const LightObj* light = G3DState::GetLightObj(lightRef[i]);

        if (light != NULL && light->IsEnable()) {
            math::VEC3 lightVec;

            /* The matrix needs the direction in which the light shines. */
            if (light->IsSpotLight()) {
                light->GetLightDir(&lightVec);

                if (lightVec.x == 0.0f && lightVec.y == 0.0f &&
                    lightVec.z == 0.0f) {

                    light->GetLightPos(&lightVec);
                    lightVec = -lightVec;
                    math::VEC3Normalize(&lightVec, &lightVec);
                }
            } else if (light->IsDiffuseLight()) {
                light->GetLightPos(&lightVec);
                lightVec = -lightVec;
                math::VEC3Normalize(&lightVec, &lightVec);
            } else {
                /* A specular light only stores the half way vector between light and view. The direction is
                   the view vector (0, 0, 1) mirrored at it. */
                math::VEC3 H;
                light->GetLightDir(&H);

                lightVec.x = -2.0f * H.z * H.x;
                lightVec.y = -2.0f * H.z * H.y;
                lightVec.z = -2.0f * H.z * H.z + 1.0f;
                math::VEC3Normalize(&lightVec, &lightVec);
            }

            op.SetNrmMapMtx(id, &lightVec, &nrmMtx, method[i]);
        } else {
            op.SetNrmMapMtx(id, NULL, &nrmMtx, method[i]);
        }
    }

    return &op;
}

} // namespace detail
} // namespace g3d
} // namespace nw4r
