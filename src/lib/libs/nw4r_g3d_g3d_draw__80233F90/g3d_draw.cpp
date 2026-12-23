/* lib/libs/nw4r_g3d_g3d_draw__80233F90/g3d_draw.cpp. Whole file, kept in src_hand/units/g3d_draw.cpp */
/* wb-unit: 80233F90 802346CC */
/* wb-flags: -lang=c++ -inline auto -ipa file -Cpp_exceptions off -fp_contract off -use_lmw_stmw off -DREVOLUTION -DNDEBUG -DNW4R_BIG_ENDIAN -DNW4R_PRODUCT -DRP_PRODUCT -DNW4R_VERSION=20070608 -DBUILD_VERSION=1 -DVERSION_RSPE01_01 -i . -i include/wb/nw4r_game -i libs/ogws/include -i libs/ogws/include/MSL -i libs/ogws/include/MSL/internal -i libs/ogws/include/nw4r */
/* wb-raw: these functions live in an unnamed namespace, and the compiler writes the file name into their names */
#include "wb/ogws_g3d.h"

/* Drawing a whole model: the loops that walk through its shapes.
 *
 * A model file contains a "byte code", a list of 8 byte commands that say which shape is drawn with which
 * material at which node. It can be drawn in that order, or first be turned into a list that is sorted by
 * distance. Both ways exist twice: for the plain model, and for a model that some animations gave its own
 * copies of materials and vertices (the "replacement").
 *
 * Based on nw4r/g3d/g3d_draw.cpp of doldecomp/ogws (CC0), changed to what this game does. */

extern "C" {
void nw4r_g3d_Draw1Mat1ShpDirectly(nw4r::g3d::ResMat mat, nw4r::g3d::ResShp shp, const nw4r::math::MTX34* viewPos,
                                   const nw4r::math::MTX34* viewNrm, u32 ctrl, nw4r::g3d::Draw1Mat1ShpSwap* swap,
                                   nw4r::g3d::G3DState::IndMtxOp* indMtxOp);
nw4r::g3d::detail::workmem::MdlZ* nw4r_g3d_detail_workmem_GetSortTemporary(void);
}

namespace nw4r {
namespace g3d {
namespace {

typedef ResByteCodeData::DrawParams DrawCommand;

/* The numbers in a draw command are stored as two bytes, the high one first. */
#define READ_ID(command, name) ((command)->name##Hi << 8 | (command)->name##Lo)

/* Collects the replacement parts of one material. A part that has no copy becomes an empty handle, which tells
   the drawing code to take the part from the model file. */
__declspec(force_export) void SetupDraw1Mat1ShpSwap(Draw1Mat1ShpSwap* swap, DrawResMdlReplacement* replacement, u32 matID) {
    if (replacement->texObjDataArray != NULL) {
        swap->texObj = ResTexObj(&replacement->texObjDataArray[matID]);
    } else {
        swap->texObj = ResTexObj(NULL);
    }

    if (replacement->tlutObjDataArray != NULL) {
        swap->tlutObj = ResTlutObj(&replacement->tlutObjDataArray[matID]);
    } else {
        swap->tlutObj = ResTlutObj(NULL);
    }

    if (replacement->texSrtDataArray != NULL) {
        swap->texSrt = ResTexSrt(&replacement->texSrtDataArray[matID]);
    } else {
        swap->texSrt = ResTexSrt(NULL);
    }

    if (replacement->chanDataArray != NULL) {
        swap->chan = ResMatChan(&replacement->chanDataArray[matID]);
    } else {
        swap->chan = ResMatChan(NULL);
    }

    if (replacement->genModeDataArray != NULL) {
        swap->genMode = ResGenMode(&replacement->genModeDataArray[matID]);
    } else {
        swap->genMode = ResGenMode(NULL);
    }

    if (replacement->matMiscDataArray != NULL) {
        swap->misc = ResMatMisc(&replacement->matMiscDataArray[matID]);
    } else {
        swap->misc = ResMatMisc(NULL);
    }

    if (replacement->pixDLArray != NULL) {
        swap->pix = ResMatPix(&replacement->pixDLArray[matID]);
    } else {
        swap->pix = ResMatPix(NULL);
    }

    if (replacement->tevColorDLArray != NULL) {
        swap->tevColor = ResMatTevColor(&replacement->tevColorDLArray[matID]);
    } else {
        swap->tevColor = ResMatTevColor(NULL);
    }

    if (replacement->indMtxAndScaleDLArray != NULL) {
        swap->indMtxAndScale = ResMatIndMtxAndScale(&replacement->indMtxAndScaleDLArray[matID]);
    } else {
        swap->indMtxAndScale = ResMatIndMtxAndScale(NULL);
    }

    if (replacement->texCoordGenDLArray != NULL) {
        swap->texCoordGen = ResMatTexCoordGen(&replacement->texCoordGenDLArray[matID]);
    } else {
        swap->texCoordGen = ResMatTexCoordGen(NULL);
    }

    if (replacement->tevDataArray != NULL) {
        swap->tev = ResTev(&replacement->tevDataArray[matID]);
    } else {
        swap->tev = ResTev(NULL);
    }

    /* The vertex tables belong to the whole model, so they need no index. */
    if (replacement->flag & DrawResMdlReplacement::FLAG_IGNORE_VTX_TABLES) {
        swap->vtxPosTable = NULL;
        swap->vtxNrmTable = NULL;
        swap->vtxClrTable = NULL;
    } else {
        swap->vtxPosTable = replacement->vtxPosTable;
        swap->vtxNrmTable = replacement->vtxNrmTable;
        swap->vtxClrTable = replacement->vtxClrTable;
    }
}

/* Translates the drawing mode of a model into the control flags for its single shapes. */
inline u32 GetShapeCtrl(u32 drawMode) {
    u32 ctrl = DRAW1MAT1SHP_CTRL_NOPPCSYNC;

    if (drawMode & RESMDL_DRAWMODE_FORCE_LIGHTOFF) {
        ctrl |= DRAW1MAT1SHP_CTRL_FORCE_LIGHTOFF;
    }
    if (drawMode & RESMDL_DRAWMODE_IGNORE_MATERIAL) {
        ctrl |= DRAW1MAT1SHP_CTRL_SKIP_MATERIAL;
    }
    return ctrl;
}

/* Draws the plain model in the order of its byte code. */
__declspec(force_export) void DrawResMdlLoop(const ResMdl mdl, const u8* byteCode, u32 drawMode) {
    ResMat prevMat;
    u32 ctrl = GetShapeCtrl(drawMode);

    for (; *byteCode != ResByteCodeData::END; byteCode += sizeof(DrawCommand)) {
        const DrawCommand* command = reinterpret_cast<const DrawCommand*>(byteCode);
        ResNode node = mdl.GetResNode(READ_ID(command, nodeId));
        ResShp shp = mdl.GetResShp(READ_ID(command, shpId));

        if (!node.IsVisible() || !shp.IsVisible()) {
            continue;
        }

        ResMat mat = mdl.GetResMat(READ_ID(command, matId));

        /* Shapes with the same material often follow each other; then the material is loaded only once. */
        nw4r_g3d_Draw1Mat1ShpDirectly(mat, shp, NULL, NULL,
                                      mat == prevMat ? ctrl | DRAW1MAT1SHP_CTRL_SKIP_MATERIAL : ctrl, NULL, detail::GetIndMtxOp(mat, node, shp));
        prevMat = mat;
    }
}

/* Draws a model with replacements in the order of its byte code. */
__declspec(force_export) void DrawResMdlLoop(const ResMdl mdl, const u8* byteCode, DrawResMdlReplacement* replacement, u32 drawMode) {
    ResMat prevMat;
    Draw1Mat1ShpSwap swap;
    u32 ctrl = GetShapeCtrl(drawMode);

    for (; *byteCode != ResByteCodeData::END; byteCode += sizeof(DrawCommand)) {
        const DrawCommand* command = reinterpret_cast<const DrawCommand*>(byteCode);
        ResNode node = mdl.GetResNode(READ_ID(command, nodeId));
        ResShp shp = mdl.GetResShp(READ_ID(command, shpId));

        /* A visibility animation writes its result into a table with one byte for each node. */
        bool visible = replacement->visArray != NULL ? replacement->visArray[node.GetID()] != 0 : node.IsVisible();
        if (!visible || !shp.IsVisible()) {
            continue;
        }

        ResMat mat = mdl.GetResMat(READ_ID(command, matId));
        SetupDraw1Mat1ShpSwap(&swap, replacement, mat.GetID());

        nw4r_g3d_Draw1Mat1ShpDirectly(mat, shp, NULL, NULL,
                                      mat == prevMat ? ctrl | DRAW1MAT1SHP_CTRL_SKIP_MATERIAL : ctrl, &swap, detail::GetIndMtxOp(mat, node, shp));
        prevMat = mat;
    }
}

/* Draws the plain model in the order of a sorted list. Hidden nodes are not in the list, so only the shape has
   to be checked here. */
__declspec(force_export) void DrawResMdlLoop(const ResMdl mdl, const detail::workmem::MdlZ* list, u32 count, u32 drawMode) {
    u32 i;
    ResMat prevMat;
    u32 ctrl = GetShapeCtrl(drawMode);

    for (i = 0; i < count; i++) {
        const detail::workmem::MdlZ& entry = list[i];
        ResShp shp = mdl.GetResShp(entry.shpID);

        if (!shp.IsVisible()) {
            continue;
        }

        ResMat mat = mdl.GetResMat(entry.matID);
        ResNode node = mdl.GetResNode(entry.nodeID);
        nw4r_g3d_Draw1Mat1ShpDirectly(mat, shp, NULL, NULL,
                                      mat == prevMat ? ctrl | DRAW1MAT1SHP_CTRL_SKIP_MATERIAL : ctrl, NULL, detail::GetIndMtxOp(mat, node, shp));
        prevMat = mat;
    }
}

/* Draws a model with replacements in the order of a sorted list. */
__declspec(force_export) void DrawResMdlLoop(const ResMdl mdl, const detail::workmem::MdlZ* list, u32 count,
                                             DrawResMdlReplacement* replacement, u32 drawMode) {
    u32 i;
    ResMat prevMat;
    Draw1Mat1ShpSwap swap;
    u32 ctrl = GetShapeCtrl(drawMode);

    for (i = 0; i < count; i++) {
        const detail::workmem::MdlZ& entry = list[i];
        ResShp shp = mdl.GetResShp(entry.shpID);

        if (!shp.IsVisible()) {
            continue;
        }

        ResMat mat = mdl.GetResMat(entry.matID);
        ResNode node = mdl.GetResNode(entry.nodeID);
        SetupDraw1Mat1ShpSwap(&swap, replacement, mat.GetID());

        nw4r_g3d_Draw1Mat1ShpDirectly(mat, shp, NULL, NULL,
                                      mat == prevMat ? ctrl | DRAW1MAT1SHP_CTRL_SKIP_MATERIAL : ctrl, &swap, detail::GetIndMtxOp(mat, node, shp));
        prevMat = mat;
    }
}

/* Turns the byte code of a model into a list that can be sorted by distance, and returns that list.
   It stands in a work area that all models share, so it is only good until the next call. */
__declspec(force_export) detail::workmem::MdlZ* SetUpMdlZ(u32* outCount, const ResMdl mdl, const math::MTX34* viewPosMtxArray,
                                                          const u8* byteCode, DrawResMdlReplacement* replacement) {
    u32 count = 0;
    u32 viewMtxNum = mdl.GetResMdlInfo().GetNumViewMtx();
    detail::workmem::MdlZ* list = nw4r_g3d_detail_workmem_GetSortTemporary();

    for (; *byteCode != ResByteCodeData::END; byteCode += sizeof(DrawCommand)) {
        const DrawCommand* command = reinterpret_cast<const DrawCommand*>(byteCode);
        u16 nodeID = READ_ID(command, nodeId);
        ResNode node = mdl.GetResNode(nodeID);

        bool visible;
        if (replacement == NULL || replacement->visArray == NULL) {
            visible = node.IsVisible();
        } else {
            visible = replacement->visArray[node.GetID()] != 0;
        }
        if (!visible) {
            continue;
        }

        detail::workmem::MdlZ& entry = list[count];
        entry.nodeID = nodeID;
        entry.matID = READ_ID(command, matId);
        entry.shpID = READ_ID(command, shpId);

        /* The distance is the Z position of the node seen from the camera. Nodes behind the last view matrix
           only take part in skinning and have no position of their own. */
        u32 mtxID = node.GetMtxID();
        if (mtxID < viewMtxNum) {
            entry.Z = viewPosMtxArray[mtxID]._23;
        } else {
            entry.Z = 0.0f;
        }

        entry.priority = command->priority;
        count++;
    }

    *outCount = count;
    return list;
}

} // namespace
} // namespace g3d
} // namespace nw4r
