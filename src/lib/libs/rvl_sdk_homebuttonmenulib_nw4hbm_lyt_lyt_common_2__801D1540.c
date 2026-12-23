/* lib/libs/rvl_sdk_homebuttonmenulib_nw4hbm_lyt_lyt_common_2__801D1540.c: InitGXTexObjFromTPL__Q36nw4hbm3lyt6detailFP9_GXTexObjP10TPLPaletteUl. Belongs to lib/libs/rvl_sdk_homebuttonmenulib_nw4hbm_lyt_lyt_common_2.c, kept apart because its declarations differ from its neighbours'. */
/* 801D1540 size 0x140 likely: position in the library object order, behaviour and call structure */
#include "wb/libs.h"

s32 TPLGet(void *arg0, u32 arg1);
/* wb-flags: -lang=c++ -inline auto -ipa file -Cpp_exceptions off -fp_contract off -use_lmw_stmw off -sdata 0 -sdata2 0 -i libs/ipl/include/global -i libs/ipl/libs/Runtime/include -i libs/ipl/libs/MSL/include -i libs/ipl/libs/RVL_SDK/include -i libs/ipl/libs/NW4R/include */
/* Based on lyt_common.cpp of the CC0 project wii-ipl (libs/ipl/libs/NW4R/src/lyt). */
#include "wb/nw4hbm_lyt.h"

namespace nw4hbm {
namespace lyt {

/* Prepares a texture object of the graphics chip from one image of a TPL file. */
void detail::InitGXTexObjFromTPL(GXTexObj* pTexObj, TPLPalette* pPalette, u32 id) {
    /* A freshly loaded file still holds offsets. Real addresses start at 0x80000000. */
    if (pPalette->descriptorArray < (TPLDescriptor*)0x80000000) {
        TPLBind(pPalette);
    }

    TPLDescriptor* pImage = TPLGet(pPalette, id);

    /* more than one level of detail means that the image has smaller copies of itself */
    GXBool mipMap = pImage->textureHeader->minLOD != pImage->textureHeader->maxLOD ? GX_TRUE : GX_FALSE;

    if (pImage->CLUTHeader != NULL) {
        GXInitTexObjCI(pTexObj, pImage->textureHeader->data, pImage->textureHeader->width, pImage->textureHeader->height,
                       static_cast<GXCITexFmt>(pImage->textureHeader->format), pImage->textureHeader->wrapS, pImage->textureHeader->wrapT, mipMap,
                       0);

        /* the colour table is loaded later, right before drawing */
        GXInitTexObjUserData(pTexObj, pImage->CLUTHeader);
    } else {
        GXInitTexObj(pTexObj, pImage->textureHeader->data, pImage->textureHeader->width, pImage->textureHeader->height,
                     static_cast<GXTexFmt>(pImage->textureHeader->format), pImage->textureHeader->wrapS, pImage->textureHeader->wrapT, mipMap);
    }

    GXInitTexObjLOD(pTexObj, pImage->textureHeader->minFilter, pImage->textureHeader->magFilter, pImage->textureHeader->minLOD,
                    pImage->textureHeader->maxLOD, pImage->textureHeader->LODBias, false, pImage->textureHeader->edgeLODEnable, GX_ANISO_1);
}

} // namespace lyt
} // namespace nw4hbm
