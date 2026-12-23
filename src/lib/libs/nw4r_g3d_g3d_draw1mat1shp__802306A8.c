/* lib/libs/nw4r_g3d_g3d_draw1mat1shp__802306A8.c: nw4r_g3d_Draw1Mat1ShpDirectly. Belongs to lib/libs/nw4r_g3d_g3d_draw1mat1shp.c, kept apart because its declarations differ from its neighbours'. */
/* 802306A8 size 0x8A0 likely: calls the G3DState Load* functions, object order */
#include "wb/libs.h"

void * nw4r_g3d_ResMat_GetResMatFur(void **arg0);
f64 pow(void);
/* wb-flags: -lang=c++ -inline auto -ipa file -Cpp_exceptions off -fp_contract off -use_lmw_stmw off -DREVOLUTION -DNDEBUG -DNW4R_BIG_ENDIAN -DNW4R_PRODUCT -DRP_PRODUCT -DNW4R_VERSION=20070608 -DBUILD_VERSION=1 -DVERSION_RSPE01_01 -i . -i include/wb/nw4r_layout -i include/wb/nw4r_game -i libs/ogws/include -i libs/ogws/include/MSL -i libs/ogws/include/MSL/internal -i libs/ogws/include/nw4r */
#include "wb/ogws_g3d.h"

/* Based on nw4r/g3d/g3d_draw1mat1shp.cpp of doldecomp/ogws (CC0), changed to what this game does. */

#include <nw4r/ut.h>
#include <revolution/BASE.h>
#include <revolution/GX.h>
#include <math.h>

extern "C" {
/* the names under which these library functions are known here */
nw4r::g3d::ResMatFur nw4r_g3d_ResMat_GetResMatFur(nw4r::g3d::ResMat* mat);
void nw4r_g3d_ResVtxFurPos_SetArray(nw4r::g3d::ResVtxFurPos* positions, unsigned long layer);
void nw4r_g3d_G3DState_LoadResShpPrimitives(const nw4r::g3d::ResShp shp, const nw4r::math::MTX34* viewPos,
                                            const nw4r::math::MTX34* viewNrm);
}

namespace nw4r {
namespace g3d {

namespace detail {
void LoadMaterial(ResMat mat, u32 ctrl, Draw1Mat1ShpSwap* swap, G3DState::IndMtxOp* indMtxOp, bool skip);
}

/* Draws one shape with one material. swap may replace parts of the material and the vertex tables of the shape.
 *
 * Fur is drawn as many thin shells around the skin. All of them use the same vertex data except for the positions, and
 * each gets its own colours: the further out a layer lies, the more it takes on the colour and the
 * transparency of the hair tips. */
extern "C" void nw4r_g3d_Draw1Mat1ShpDirectly(ResMat mat, ResShp shp, const math::MTX34* viewPos, const math::MTX34* viewNrm,
                                              u32 ctrl, Draw1Mat1ShpSwap* swap, G3DState::IndMtxOp* indMtxOp) {
    /* for the layers of fur */
    f32 alphaRate, colorRate;
    GXColor furColor; /* material colour of the layer */
    u8 shade;
    u32 numLayer;
    u16 layer;

    if (!(ctrl & DRAW1MAT1SHP_CTRL_NOPPCSYNC)) {
        ut::LC::QueueWait(0);
        PPCSync();
    }

    bool skipMaterial = false;
    bool hasFur = false;
    ResMatFur fur(NULL);

    if (mat.IsValid()) {
        if (ctrl & DRAW1MAT1SHP_CTRL_SKIP_MATERIAL) {
            skipMaterial = true;
        }

        fur = nw4r_g3d_ResMat_GetResMatFur(&mat);
        if (fur.IsValid()) {
            hasFur = true;
        }
    } else {
        skipMaterial = true;
    }

    detail::LoadMaterial(mat, ctrl, swap, indMtxOp, skipMaterial);

    if (shp.IsValid() && shp.IsVisible()) {
        if (hasFur) {
            GXColorSrc matSrc[4];
            GXAttnFn attnFn[4];
            GXChannelID channels[4] = {GX_COLOR0, GX_ALPHA0, GX_COLOR1, GX_ALPHA1};

            f32 alphaPower = fur.ref().alphaPower;
            f32 colorPower = fur.ref().colorPower;

            bool noSwap = swap == NULL;

            /* the colours at the skin and at the tips, and the one that tells the shader about the layer */
            GXColor rootColor, tipColor, layerColor;

            /* An indirect texture can bend the hairs, more so towards the tips. */
            bool bendsFur[3];
            s8 indScale[3];
            math::MTX34 indMtx[3];

            ResMatTevColor tevColor = (noSwap || !swap->tevColor.IsValid()) ? mat.GetResMatTevColor() : swap->tevColor;
            tevColor.GXGetTevKColor(GX_KCOLOR0, &rootColor);
            tevColor.GXGetTevKColor(GX_KCOLOR1, &tipColor);
            tevColor.GXGetTevKColor(GX_KCOLOR2, &layerColor);
            shade = layerColor.g;

            GXColor matColor[2];
            ResMatChan chan = (noSwap || !swap->chan.IsValid()) ? mat.GetResMatChan() : swap->chan;
            chan.GXGetChanMatColor(GX_COLOR0, &matColor[0]);
            chan.GXGetChanMatColor(GX_COLOR1, &matColor[1]);

            for (u8 i = 0; i < 4; i++) {
                chan.GXGetChanCtrl(channels[i], NULL, NULL, &matSrc[i], NULL, NULL, &attnFn[i]);
            }

            ResMatMisc misc = (noSwap || !swap->misc.IsValid()) ? mat.GetResMatMisc() : swap->misc;
            ResMatIndMtxAndScale ind = (noSwap || !swap->indMtxAndScale.IsValid()) ? mat.GetResMatIndMtxAndScale()
                                                                                   : swap->indMtxAndScale;

            for (u32 i = 0; i < 3; i++) {
                GXIndTexMtxID id = static_cast<GXIndTexMtxID>(i + 1);
                ResMatMiscData::IndirectMethod method;
                s8 lightRef;
                misc.GetIndirectTexMtxCalcMethod(id, &method, &lightRef);

                if (method == ResMatMiscData::FUR) {
                    bendsFur[i] = true;
                    ind.GXGetIndTexMtx(id, &indMtx[i], &indScale[i]);
                } else {
                    bendsFur[i] = false;
                }
            }

            G3DState::LoadResShpPrePrimitive(shp);

            if (ctrl & DRAW1MAT1SHP_CTRL_CULL_FRONT) {
                fifo::GDSetCullMode(GX_CULL_FRONT);
                G3DState::Invalidate(G3DState::INVALIDATE_SHP);
            }

            ResVtxFurPos positions = shp.GetResVtxFurPos();
            numLayer = positions.ref().numLayer;

            for (layer = 0; layer < numLayer; layer++) {
                f32 rate = fur.GetLyrRate(layer); /* 0 at the skin, 1 at the tips */
                f32 rootRate = 1.0f - rate;
                alphaRate = pow(rate, alphaPower);
                colorRate = pow(rate, colorPower);

                f32 shadeRate = pow(rate, 4.0);

                layerColor.r = 255.0f * rate;
                layerColor.g = shade * shadeRate;
                GXSetTevKColor(GX_KCOLOR2, layerColor);

                for (u8 i = 0; i < 3; i++) {
                    if (bendsFur[i]) {
                        const math::MTX34& mtx = indMtx[i];
                        f32 bend[2][3] = {{rate * mtx._00, rate * mtx._01, mtx._02}, {rate * mtx._10, rate * mtx._11, mtx._12}};
                        GXSetIndTexMtx(static_cast<GXIndTexMtxID>(i + 1), bend, indScale[i]);
                    }
                }

                furColor.r = rootColor.r * rootRate + tipColor.r * rate;
                furColor.g = rootColor.g * rootRate + tipColor.g * rate;
                furColor.b = rootColor.b * rootRate + tipColor.b * rate;
                furColor.a = rootColor.a * (1.0f - alphaRate) + tipColor.a * alphaRate;

                for (u8 i = 0; i < 2; i++) {
                    u8 id = i * 2; /* the colour; its alpha follows */

                    /* Nothing to do when both come from the vertices. */
                    if (matSrc[id] == GX_SRC_REG || matSrc[id + 1] == GX_SRC_REG) {
                        GXColor color;

                        /* A channel for highlights keeps its own colour; it only fades in towards the tips. */
                        if (attnFn[id] == GX_AF_SPEC) {
                            color.r = colorRate * matColor[i].r;
                            color.g = colorRate * matColor[i].g;
                            color.b = colorRate * matColor[i].b;
                        } else {
                            color.r = furColor.r;
                            color.g = furColor.g;
                            color.b = furColor.b;
                        }

                        color.a = attnFn[id + 1] == GX_AF_SPEC ? matColor[i].a : furColor.a;

                        fifo::GDSetChanMatColor(static_cast<GXChannelID>(channels[id] & 1), color);
                    }
                }

                nw4r_g3d_ResVtxFurPos_SetArray(&positions, layer);
                nw4r_g3d_G3DState_LoadResShpPrimitives(shp, viewPos, viewNrm);
            }
        } else {
            if (!(ctrl & DRAW1MAT1SHP_CTRL_NOSWAPSHP)) {
                G3DState::LoadResShpPrePrimitive(shp);

                if (swap != NULL) {
                    if (swap->vtxPosTable != NULL) {
                        ResVtxPos(swap->vtxPosTable[shp.ref().idVtxPosition])
                            .SetArray();
                    }

                    if (swap->vtxNrmTable != NULL) {
                        int nrmID = shp.ref().idVtxNormal;

                        if (nrmID >= 0) {
                            ResVtxNrm(swap->vtxNrmTable[nrmID]).SetArray();
                        }
                    }

                    if (swap->vtxClrTable != NULL) {
                        int clrID = shp.ref().idVtxColor[0];

                        if (clrID >= 0) {
                            ResVtxClr(swap->vtxClrTable[clrID])
                                .SetArray(GX_VA_CLR0);
                        }

                        clrID = shp.ref().idVtxColor[1];

                        if (clrID >= 0) {
                            ResVtxClr(swap->vtxClrTable[clrID])
                                .SetArray(GX_VA_CLR1);
                        }
                    }
                }
            }

            if (ctrl & DRAW1MAT1SHP_CTRL_CULL_FRONT) {
                fifo::GDSetCullMode(GX_CULL_FRONT);
                G3DState::Invalidate(G3DState::INVALIDATE_SHP);
            }

            nw4r_g3d_G3DState_LoadResShpPrimitives(shp, viewPos, viewNrm);
        }
    }
}

} // namespace g3d
} // namespace nw4r
