/* lib/libs/nw4r_g3d_res_g3d_resmdl_2__8021DC54.c: Init__Q34nw4r3g3d6ResMdlFv. Belongs to lib/libs/nw4r_g3d_res_g3d_resmdl_2.c, kept apart because its declarations differ from its neighbours'. */
/* 8021DC54 size 0x598 likely: DC store of every sub-resource */
#include "wb/libs.h"

/* wb-flags: -lang=c++ -inline auto -ipa file -Cpp_exceptions off -fp_contract off -use_lmw_stmw off -DREVOLUTION -DNDEBUG -DNW4R_BIG_ENDIAN -DNW4R_PRODUCT -DRP_PRODUCT -DNW4R_VERSION=20070608 -DBUILD_VERSION=1 -DVERSION_RSPE01_01 -i . -i include/wb/nw4r_layout -i libs/ogws/include -i libs/ogws/include/MSL -i libs/ogws/include/MSL/internal -i libs/ogws/include/nw4r */
#include "wb/ogws_g3d.h"

namespace nw4r {
namespace g3d {

/* Prepares a freshly loaded model for drawing. Shapes enter the addresses of their vertex tables. Display
 * lists and vertex data are written back from the processor cache to memory, because the graphics chip reads them
 * from there. */
void ResMdl::Init() {
    u32 i;

    u32 materialNum = ofs_to_obj<ResDic>(ref().toResMatDic).GetNumData();
    for (i = 0; i < materialNum; i++) {
        ResMat(ofs_to_obj<ResDic>(ref().toResMatDic)[static_cast<int>(i)]).Init();
    }

    u32 shapeNum = ofs_to_obj<ResDic>(ref().toResShpDic).GetNumData();
    for (i = 0; i < shapeNum; i++) {
        ResShp(ofs_to_obj<ResDic>(ref().toResShpDic)[static_cast<int>(i)]).Init();
    }

    u32 positionsNum = ofs_to_obj<ResDic>(ref().toResVtxPosDic).GetNumData();
    for (i = 0; i < positionsNum; i++) {
        ResVtxPos(ofs_to_obj<ResDic>(ref().toResVtxPosDic)[static_cast<int>(i)]).Init();
    }

    u32 normalsNum = ofs_to_obj<ResDic>(ref().toResVtxNrmDic).GetNumData();
    for (i = 0; i < normalsNum; i++) {
        ResVtxNrm(ofs_to_obj<ResDic>(ref().toResVtxNrmDic)[static_cast<int>(i)]).Init();
    }

    u32 colorsNum = ofs_to_obj<ResDic>(ref().toResVtxClrDic).GetNumData();
    for (i = 0; i < colorsNum; i++) {
        ResVtxClr(ofs_to_obj<ResDic>(ref().toResVtxClrDic)[static_cast<int>(i)]).Init();
    }

    u32 texCoordsNum = ofs_to_obj<ResDic>(ref().toResVtxTexCoordDic).GetNumData();
    for (i = 0; i < texCoordsNum; i++) {
        ResVtxTexCoord(ofs_to_obj<ResDic>(ref().toResVtxTexCoordDic)[static_cast<int>(i)]).Init();
    }

    u32 furVectorsNum = ofs_to_obj<ResDic>(ref().toResVtxFurVecDic).GetNumData();
    for (i = 0; i < furVectorsNum; i++) {
        ResVtxFurVec(ofs_to_obj<ResDic>(ref().toResVtxFurVecDic)[static_cast<int>(i)]).Init();
    }

    u32 furPositionsNum = ofs_to_obj<ResDic>(ref().toResVtxFurPosDic).GetNumData();
    for (i = 0; i < furPositionsNum; i++) {
        ResVtxFurPos(ofs_to_obj<ResDic>(ref().toResVtxFurPosDic)[static_cast<int>(i)]).Init();
    }
}

} // namespace g3d
} // namespace nw4r
