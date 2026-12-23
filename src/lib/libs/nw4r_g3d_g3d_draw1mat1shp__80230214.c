/* lib/libs/nw4r_g3d_g3d_draw1mat1shp__80230214.c: LoadMaterial__Q34nw4r3g3d6detailFQ34nw4r3g3d6ResMatUlPQ34nw4r3g3d16Draw1Mat1ShpSwapPQ44nw4r3g3d8G3DState8IndMtxOpb. Belongs to lib/libs/nw4r_g3d_g3d_draw1mat1shp.c, kept apart because its declarations differ from its neighbours'. */
/* 80230214 size 0x494 guess: calls the G3DState Load* functions, object order */
#include "wb/libs.h"

/* wb-flags: -lang=c++ -inline auto -ipa file -Cpp_exceptions off -fp_contract off -use_lmw_stmw off -DREVOLUTION -DNDEBUG -DNW4R_BIG_ENDIAN -DNW4R_PRODUCT -DRP_PRODUCT -DNW4R_VERSION=20070608 -DBUILD_VERSION=1 -DVERSION_RSPE01_01 -i . -i include/wb/nw4r_layout -i include/wb/nw4r_game -i libs/ogws/include -i libs/ogws/include/MSL -i libs/ogws/include/MSL/internal -i libs/ogws/include/nw4r */
#include "wb/ogws_g3d.h"

/* Based on nw4r/g3d/g3d_draw1mat1shp.cpp of doldecomp/ogws (CC0), changed to what this game does. */

namespace nw4r {
namespace g3d {
namespace detail {

/* Sends a material to the graphics chip. Every part of it can be replaced: where swap has a part of its own, that one
 * is used, otherwise the one of the material. indMtxOp, if there is one, changes the matrices of the indirect textures
 * (normal maps, for example). With skip the chip still has the right material from the shape before, and only those
 * matrices are loaded. */
void LoadMaterial(ResMat mat, u32 ctrl, Draw1Mat1ShpSwap* swap, G3DState::IndMtxOp* indMtxOp, bool skip) {
    if (!skip) {
        ResMatMisc misc(NULL);

        if (swap == NULL || !swap->misc.IsValid()) {
            misc = mat.GetResMatMisc();
        } else {
            misc = swap->misc;
        }

        /* fog, blending and textures */
        int fogID = misc.GetFogIdx();
        G3DState::LoadFog(fogID);
        G3DState::LoadResMatMisc(misc);

        if (swap == NULL || !swap->tlutObj.IsValid()) {
            G3DState::LoadResTlutObj(mat.GetResTlutObj());
        } else {
            G3DState::LoadResTlutObj(swap->tlutObj);
        }

        if (swap == NULL || !swap->texObj.IsValid()) {
            G3DState::LoadResTexObj(mat.GetResTexObj());
        } else {
            G3DState::LoadResTexObj(swap->texObj);
        }

        if (swap == NULL || !swap->genMode.IsValid()) {
            G3DState::LoadResGenMode(mat.GetResGenMode());
        } else {
            G3DState::LoadResGenMode(swap->genMode);
        }

        if (swap == NULL || !swap->tev.IsValid()) {
            G3DState::LoadResTev(mat.GetResTev());
        } else {
            G3DState::LoadResTev(swap->tev);
        }

        if (swap == NULL || !swap->pix.IsValid()) {
            G3DState::LoadResMatPix(mat.GetResMatPix());
        } else {
            G3DState::LoadResMatPix(swap->pix);
        }

        if (swap == NULL || !swap->tevColor.IsValid()) {
            G3DState::LoadResMatTevColor(mat.GetResMatTevColor());
        } else {
            G3DState::LoadResMatTevColor(swap->tevColor);
        }

        if (swap == NULL || !swap->indMtxAndScale.IsValid()) {
            if (indMtxOp != NULL) {
                G3DState::LoadResMatIndMtxAndScale(
                    mat.GetResMatIndMtxAndScale(), *indMtxOp);
            } else {
                G3DState::LoadResMatIndMtxAndScale(
                    mat.GetResMatIndMtxAndScale());
            }
        } else {
            if (indMtxOp != NULL) {
                G3DState::LoadResMatIndMtxAndScale(swap->indMtxAndScale,
                                                   *indMtxOp);
            } else {
                G3DState::LoadResMatIndMtxAndScale(swap->indMtxAndScale);
            }
        }

        /* Lights and the colours of the material. The light set tells which lights count for which part. */
        u32 diffColorMask, diffAlphaMask;
        u32 specColorMask, specAlphaMask;

        GXColor ambColor;
        AmbLightObj ambLight;

        G3DState::LoadLightSet(misc.GetLightSetIdx(), &diffColorMask,
                               &diffAlphaMask, &specColorMask, &specAlphaMask,
                               &ambLight);

        ambColor.r = ambLight.r;
        ambColor.g = ambLight.g;
        ambColor.b = ambLight.b;
        ambColor.a = ambLight.a;

        if (swap == NULL || !swap->chan.IsValid()) {
            G3DState::LoadResMatChan(
                mat.GetResMatChan(), diffColorMask, diffAlphaMask,
                specColorMask, specAlphaMask, ambColor,
                (ctrl & DRAW1MAT1SHP_CTRL_FORCE_LIGHTOFF) ? true : false);
        } else {
            G3DState::LoadResMatChan(
                swap->chan, diffColorMask, diffAlphaMask, specColorMask,
                specAlphaMask, ambColor,
                (ctrl & DRAW1MAT1SHP_CTRL_FORCE_LIGHTOFF) ? true : false);
        }

        /* where the textures lie */
        if (swap == NULL || !swap->texCoordGen.IsValid()) {
            G3DState::LoadResMatTexCoordGen(mat.GetResMatTexCoordGen());
        } else {
            G3DState::LoadResMatTexCoordGen(swap->texCoordGen);
        }

        if (swap == NULL || !swap->texSrt.IsValid()) {
            G3DState::LoadResTexSrt(mat.GetResTexSrt());
        } else {
            G3DState::LoadResTexSrt(swap->texSrt);
        }

    } else if (indMtxOp != NULL) {
        /* The indirect matrices depend on the light and the camera, so they are needed for each shape. */
        if (swap == NULL || !swap->indMtxAndScale.IsValid()) {
            G3DState::IndTexMtxInfo info;
            (*indMtxOp)(&info);
            info.FifoSend();
        } else {
            G3DState::LoadResMatIndMtxAndScale(swap->indMtxAndScale,
                                               *indMtxOp);
        }
    }
}

} // namespace detail
} // namespace g3d
} // namespace nw4r
