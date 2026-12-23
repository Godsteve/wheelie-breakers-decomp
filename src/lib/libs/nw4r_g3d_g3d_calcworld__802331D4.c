/* lib/libs/nw4r_g3d_g3d_calcworld__802331D4.c: CalcWorld__Q24nw4r3g3dFPQ34nw4r4math5MTX34PUlPCUcPCQ34nw4r4math5MTX34Q34nw4r3g3d6ResMdlPQ34nw4r3g3d9AnmObjChrPQ34nw4r3g3d16FuncObjCalcWorldUl. Belongs to lib/libs/nw4r_g3d_g3d_calcworld.c, kept apart because its declarations differ from its neighbours'. */
/* 802331D4 size 0x5C4 proven: looks up its bytecode by name (NodeTree / NodeMix) */
#include "wb/libs.h"

/* wb-flags: -lang=c++ -inline auto -ipa file -Cpp_exceptions off -fp_contract off -use_lmw_stmw off -DREVOLUTION -DNDEBUG -DNW4R_BIG_ENDIAN -DNW4R_PRODUCT -DRP_PRODUCT -DNW4R_VERSION=20070608 -DBUILD_VERSION=1 -DVERSION_RSPE01_01 -i . -i include/wb/nw4r_game -i libs/ogws/include -i libs/ogws/include/MSL -i libs/ogws/include/MSL/internal -i libs/ogws/include/nw4r */
#include "wb/ogws_g3d.h"

/* Based on nw4r/g3d/g3d_calcworld.cpp of doldecomp/ogws (CC0), changed to what this game does. */

extern "C" {
u32 nw4r_g3d_CalcWorldMtx_Xsi(nw4r::math::MTX34* world, nw4r::math::VEC3* scale,
                                         const nw4r::math::MTX34* parentWorld, const nw4r::math::VEC3* parentScale,
                                         u32 parentAttr, const nw4r::g3d::ChrAnmResult* pose);
u32 nw4r_g3d_CalcWorldMtx_Maya(nw4r::math::MTX34* world, nw4r::math::VEC3* scale,
                                         const nw4r::math::MTX34* parentWorld, const nw4r::math::VEC3* parentScale,
                                         u32 parentAttr, const nw4r::g3d::ChrAnmResult* pose);
}

namespace nw4r {
namespace g3d {

/* Calculates the world matrices of all nodes of a model.
 *
 * The model file holds a list of commands in which every parent comes before its children, so one pass from
 * front to back is enough. For each node the pose (from the animation or from the model) is combined with the
 * matrix of its parent. The callbacks give the game three chances to interfere: before a node, after a node
 * and at the end. rootAttrib says what is known about the matrix of the whole model. */
void CalcWorld(math::MTX34* modelMtxArray, u32* modelMtxAttribArray,
               const u8* byteCode, const math::MTX34* baseMtx, ResMdl mdl,
               AnmObjChr* anmChr, FuncObjCalcWorld* funcObj, u32 rootAttrib) {

    ChrAnmResult work;
    const ChrAnmResult* result = NULL;

    /* The caller may hand over the command list; otherwise it is looked up in the model file. */
    if (byteCode == NULL) {
        byteCode = mdl.GetResByteCode("NodeTree");

        if (byteCode == NULL) {
            return;
        }
    }

    bool xsi = mdl.GetResMdlInfo().GetScalingRule() == SCALINGRULE_SOFTIMAGE;
    bool ignoreTrans = detail::WorldMtxAttr::IsIgnoreTrans(rootAttrib);

    /* Scales are kept apart from the matrices until the end, because not every rule hands them on to the
       children in the same way. */
    math::VEC3* scaleArray = detail::workmem::GetScaleTemporary();
    scaleArray[0].x = scaleArray[0].y = scaleArray[0].z = 1.0f;

    math::MTX34Copy(modelMtxArray, baseMtx);

    u32* mtxIDArray = detail::workmem::GetMtxIDTemporary();
    u32 numMtxID = 0;

    modelMtxAttribArray[0] = rootAttrib;

    while (*byteCode != ResByteCodeData::END) {
        if (*byteCode == ResByteCodeData::CALC) {
            const ResByteCodeData::CalcParams* command = reinterpret_cast<const ResByteCodeData::CalcParams*>(byteCode);
            u32 nodeID = (command->nodeIdHi << 8) + command->nodeIdLo;

            u32 parentMtxID =
                (command->parentMtxIdHi << 8) + command->parentMtxIdLo;

            ResNode node = mdl.GetResNode(nodeID);

            u32 mtxID = node.GetMtxID();
            mtxIDArray[numMtxID++] = mtxID;

            math::MTX34* modelMtx = &modelMtxArray[mtxID];
            math::VEC3* scale = &scaleArray[mtxID];

            math::MTX34* parentModelMtx = &modelMtxArray[parentMtxID];
            math::VEC3* parentScale = &scaleArray[parentMtxID];

            u32 parentAttr = modelMtxAttribArray[parentMtxID];

            /* The pose comes from the animation. Without one, or when it does not move this node, the node
               rests in the position the model was built in. */
            if (anmChr != NULL) {
                result = anmChr->GetResult(&work, node.GetID());
            }

            if (anmChr == NULL || result->flags == 0) {
                node.CalcChrAnmResult(&work);
                result = &work;
            }

            /* "Ignore translation": all nodes but the root keep the place they have in the model. The stored
               result of the animation must stay as it is, so a copy is changed. */
            if (nodeID != 0 && ignoreTrans) {
                if (result != &work) {
                    work = *result;
                    result = &work;
                }

                work.flags |= ChrAnmResult::FLAG_PATCH_TRANS;
                node.PatchChrAnmResult(&work);
            }

            if (funcObj != NULL) {
                if (result != &work) {
                    work = *result;
                    result = &work;
                }

                funcObj->CheckCallbackA(nodeID, &work, mdl);
            }

            /* The three modelling programs combine the scale of a parent with its children differently. */
            if (xsi) {
                modelMtxAttribArray[mtxID] = nw4r_g3d_CalcWorldMtx_Xsi(
                    modelMtx, scale, parentModelMtx, parentScale,
                    parentAttr, result);
            } else if (result->flags & ChrAnmResult::FLAG_SSC_APPLY) {
                modelMtxAttribArray[mtxID] =
                    nw4r_g3d_CalcWorldMtx_Maya(
                        modelMtx, scale, parentModelMtx, parentScale,
                        parentAttr, result);
            } else {
                modelMtxAttribArray[mtxID] = detail::dcc::CalcWorldMtx_Basic(
                    modelMtx, scale, parentModelMtx, parentScale,
                    parentAttr, result);
            }

            modelMtxAttribArray[mtxID] = detail::WorldMtxAttr::SetBillboard(
                modelMtxAttribArray[mtxID], node.GetBillboardMode());

            if (funcObj != NULL) {
                funcObj->CheckCallbackB(nodeID, modelMtx, scale,
                                         &modelMtxAttribArray[mtxID], mdl);
            }

            byteCode += sizeof(ResByteCodeData::CalcParams);

        } else {
            /* The only other command: one matrix is an exact copy of another. */
            const ResByteCodeData::MtxDupParams* command = reinterpret_cast<const ResByteCodeData::MtxDupParams*>(byteCode);
            u32 toMtxID = (command->toMtxIdHi << 8) + command->toMtxIdLo;

            u32 fromMtxID =
                (command->fromMtxIdHi << 8) + command->fromMtxIdLo;

            mtxIDArray[numMtxID++] = toMtxID;

            modelMtxAttribArray[toMtxID] = modelMtxAttribArray[fromMtxID];

            math::MTX34Copy(&modelMtxArray[toMtxID],
                            &modelMtxArray[fromMtxID]);

            scaleArray[toMtxID] = scaleArray[fromMtxID];

            byteCode += sizeof(ResByteCodeData::MtxDupParams);
        }
    }

    /* All children are done, now every matrix takes in its own scale. */
    for (u32 i = 0; i < numMtxID; i++) {
        u32 mtxID = mtxIDArray[i];

        if (scaleArray[mtxID].x == 1.0f && scaleArray[mtxID].y == 1.0f &&
            scaleArray[mtxID].z == 1.0f) {
            continue;
        }

        math::MTX34Scale(&modelMtxArray[mtxID], &modelMtxArray[mtxID],
                         &scaleArray[mtxID]);
    }

    if (funcObj != NULL) {
        funcObj->CheckCallbackC(modelMtxArray, mdl);
    }
}

} // namespace g3d
} // namespace nw4r
