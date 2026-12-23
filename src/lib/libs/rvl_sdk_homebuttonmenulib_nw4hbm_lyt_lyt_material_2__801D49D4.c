/* lib/libs/rvl_sdk_homebuttonmenulib_nw4hbm_lyt_lyt_material_2__801D49D4.c: SetupGX__Q36nw4hbm3lyt8MaterialFbUc. Belongs to lib/libs/rvl_sdk_homebuttonmenulib_nw4hbm_lyt_lyt_material_2.c, kept apart because its declarations differ from its neighbours'. */
/* 801D49D4 size 0xEB4 likely: position in the library object order, behaviour and call structure */
#include "wb/libs.h"

s32 GXGetTexObjFmt(void *arg0);
s32 GXGetTexObjUserData(void *arg0);
void MultipleAlpha__Q34nw4r3lyt6detailFQ34nw4r2ut5ColorUc(void *arg0, void *arg1, u32 arg2);
/* wb-flags: -lang=c++ -ipa file -inline auto -fp_contract off -Cpp_exceptions off -use_lmw_stmw off -sdata 0 -sdata2 0 -DNDEBUG=1 -DTARGET_RVL -i libs/ipl/include/global -i libs/ipl/libs/NW4R/include -i libs/ipl/libs/RVL_SDK/include -i libs/ipl/libs/MSL/include */
#include "wb/hbm_lyt.h"

using namespace nw4hbm;
using namespace nw4hbm::lyt;

#include "wb/hbm_material.h"
#include "wb/hbm_material_mtx.h"

/* The library function is listed under its nw4r name. */
extern "C" ut::Color MultipleAlpha__Q34nw4r3lyt6detailFQ34nw4r2ut5ColorUc(const ut::Color color, u8 alpha);

namespace {
bool operator==(const GXColorS10 &a, const GXColorS10 &b) {
    return a.r == b.r && a.g == b.g && a.b == b.b && a.a == b.a;
}
bool operator!=(const GXColorS10 &a, const GXColorS10 &b) {
    return !(a == b);
}

/* The chip numbers its texture matrices in steps of three rows. */
inline u32 MatrixOfTransform(u32 index) {
    return index * 3 + GX_TEXMTX0;
}

/* Number of the transform that belongs to a texture matrix. A matrix takes up three rows of the matrix memory. */
inline u32 TransformOfMatrix(u32 matrix) {
    return (matrix - GX_TEXMTX0) / 3;
}

/* Matrix of an indirect texture: scale and rotation around the corner, then the movement. */
void CalcIndirectMatrix(Mtx23 mtx, const TexSRT &transform) {
    f32 cosR = math::CosDeg(transform.rotate);
    f32 sinR = math::SinDeg(transform.rotate);

    mtx[0][0] = cosR * transform.scale.x;
    mtx[0][1] = -sinR * transform.scale.y;
    mtx[0][2] = transform.translate.x;

    mtx[1][0] = sinR * transform.scale.x;
    mtx[1][1] = cosR * transform.scale.y;
    mtx[1][2] = transform.translate.y;
}
}

/* Prepares the graphics chip for drawing with this material. The colour of a pixel is worked out in up
 * to 16 steps, the TEV stages. If the layout file describes the stages they are used as they are,
 * otherwise a simple set is built here: mix the textures, colour the result between the two
 * material colours, multiply by the colour of the corners.
 *
 * modulateVertexColor: the corners are not all plain white, so their colour matters.
 * alpha: transparency of the pane together with its parents.
 * The result says whether the caller has to send corner colours. */
bool Material::SetupGX(bool modulateVertexColor, u8 alpha) {
    /* Blend factors for three and more textures. They are packed into the single
     * channels of the constant colours 3 and 2, one channel per texture. */
    static GXTevKColorSel sBlendColor[GX_MAX_TEXMAP] = {
        GX_TEV_KCSEL_K3_A, GX_TEV_KCSEL_K3_B, GX_TEV_KCSEL_K3_G, GX_TEV_KCSEL_K3_R,
        GX_TEV_KCSEL_K2_A, GX_TEV_KCSEL_K2_B, GX_TEV_KCSEL_K2_G, GX_TEV_KCSEL_K2_R};
    static GXTevKAlphaSel sBlendAlpha[GX_MAX_TEXMAP] = {
        GX_TEV_KASEL_K3_A, GX_TEV_KASEL_K3_B, GX_TEV_KASEL_K3_G, GX_TEV_KASEL_K3_R,
        GX_TEV_KASEL_K2_A, GX_TEV_KASEL_K2_B, GX_TEV_KASEL_K2_G, GX_TEV_KASEL_K2_R};

    bool useVertexColor = true;
    bool useMaterialColor = false;

    /* where the base colour comes from: the corners (VTX) or the material (REG) */
    GXSetNumChans(1);
    if (IsChanCtrlCap()) {
        ChanCtrl *channel = GetChanCtrlAry();

        GXSetChanCtrl(GX_COLOR0, false, GX_SRC_REG, channel->GetColorSrc(), GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
        GXSetChanCtrl(GX_ALPHA0, false, GX_SRC_REG, channel->GetAlphaSrc(), GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);

        useVertexColor = channel->GetColorSrc() == GX_SRC_VTX || channel->GetAlphaSrc() == GX_SRC_VTX;
        useMaterialColor = channel->GetColorSrc() == GX_SRC_REG || channel->GetAlphaSrc() == GX_SRC_REG;
    } else {
        GXSetChanCtrl(GX_COLOR0A0, false, GX_SRC_REG, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    }

    bool useBaseColor = false;      /* the base colour is not plain white and needs a stage of its own */
    if (useVertexColor) {
        useBaseColor = useBaseColor || modulateVertexColor;
    }
    if (useMaterialColor) {
        ut::Color color(ut::Color::WHITE);
        if (IsMatColorCap()) {
            color = *GetMatColAry();
        }
        color = MultipleAlpha__Q34nw4r3lyt6detailFQ34nw4r2ut5ColorUc(color, alpha);
        GXSetChanMatColor(GX_COLOR0A0, color);
        useBaseColor = useBaseColor || color != ut::Color::WHITE;
    }

    /* texture coordinates; note which transforms are really needed */
    bool hasTransform = false;
    bool isTransformUsed[MAX_TEX_SRT];
    for (int i = 0; i < (int)ARRAY_LENGTH(isTransformUsed); i++) {
        isTransformUsed[i] = false;
    }

    GXSetNumTexGens(mGXMemNum.texCoordGen);
    if (mGXMemNum.texCoordGen) {
        TexCoordGen *generators = GetTexCoordGenAry();
        for (int i = 0; i < mGXMemNum.texCoordGen; i++) {
            u32 matrix = generators[i].GetTexMtx();
            if (generators[i].GetTexGenType() == GX_TG_MTX2x4 && matrix != GX_IDENTITY) {
                isTransformUsed[TransformOfMatrix(matrix)] = true;
                hasTransform = true;
            }
            GXSetTexCoordGen(static_cast<GXTexCoordID>(i), generators[i].GetTexGenType(), generators[i].GetTexGenSrc(), matrix);
        }
    }

    if (hasTransform) {
        TexSRT *const transforms = GetTexSRTAry();
        for (u8 i = 0; i < mGXMemNum.texSRT; i++) {
            if (isTransformUsed[i]) {
                math::MTX34 matrix;
                CalcTextureMtx(&matrix, transforms[i]);
                GXLoadTexMtxImm(matrix, MatrixOfTransform(i), GX_MTX2x4);
            }
        }
    }

    /* textures; the formats with 16 and 256 colours also need their palette loaded */
    if (mGXMemNum.texMap) {
        u32 paletteSlot = GX_TLUT0;
        GXTexObj *textures = GetTexMapAry();

        for (int i = 0; i < mGXMemNum.texMap; i++) {
            GXTexObj texture = textures[i];
            int format = GXGetTexObjFmt(&texture);

            if (format == GX_TF_C4 || format == GX_TF_C8) {
                TPLClutHeader *header = static_cast<TPLClutHeader *>(GXGetTexObjUserData(&texture));
                if (header) {
                    GXTlutObj palette;
                    GXInitTlutObj(&palette, header->data, header->format, header->numEntries);
                    GXLoadTlut(&palette, paletteSlot);
                    GXInitTexObjTlut(&texture, paletteSlot);
                    paletteSlot++;
                }
            }

            GXLoadTexObj(&texture, (GXTexMapID)i);
        }
    }

    GXSetTevColorS10(GX_TEVREG0, mTevCols[TEVCOLOR_REG0]);
    GXSetTevColorS10(GX_TEVREG1, mTevCols[TEVCOLOR_REG1]);
    GXSetTevColorS10(GX_TEVREG2, mTevCols[TEVCOLOR_REG2]);

    GXSetTevKColor(GX_KCOLOR0, mTevKCols[GX_KCOLOR0]);
    GXSetTevKColor(GX_KCOLOR1, mTevKCols[GX_KCOLOR1]);
    GXSetTevKColor(GX_KCOLOR2, mTevKCols[GX_KCOLOR2]);
    GXSetTevKColor(GX_KCOLOR3, mTevKCols[GX_KCOLOR3]);

    if (IsTevSwapCap()) {
        TevSwapMode *tables = GetTevSwapAry();
        for (int i = 0; i < GX_MAX_TEVSWAP; i++) {
            GXSetTevSwapModeTable(static_cast<GXTevSwapSel>(i), tables[i].GetR(), tables[i].GetG(), tables[i].GetB(), tables[i].GetA());
        }
    } else {
        GXSetTevSwapModeTable(GX_TEV_SWAP0, GX_CH_RED, GX_CH_GREEN, GX_CH_BLUE, GX_CH_ALPHA);
        GXSetTevSwapModeTable(GX_TEV_SWAP1, GX_CH_RED, GX_CH_RED, GX_CH_RED, GX_CH_ALPHA);
        GXSetTevSwapModeTable(GX_TEV_SWAP2, GX_CH_GREEN, GX_CH_GREEN, GX_CH_GREEN, GX_CH_ALPHA);
        GXSetTevSwapModeTable(GX_TEV_SWAP3, GX_CH_BLUE, GX_CH_BLUE, GX_CH_BLUE, GX_CH_ALPHA);
    }

    bool hasIndirectTransform = false;
    bool isIndirectTransformUsed[MAX_IND_SRT];
    for (int i = 0; i < (int)ARRAY_LENGTH(isIndirectTransformUsed); i++) {
        isIndirectTransformUsed[i] = false;
    }

    if (mGXMemNum.tevStage) {
        /* the layout file describes every stage */
        GXSetNumTevStages(mGXMemNum.tevStage);

        TevStage *stages = GetTevStageAry();
        for (int i = 0; i < mGXMemNum.tevStage; i++) {
            GXTevStageID stage = static_cast<GXTevStageID>(i);

            GXSetTevOrder(stage, stages[i].GetTexCoordGen(), stages[i].GetTexMap(), stages[i].GetColorChan());
            GXSetTevSwapMode(stage, stages[i].GetRasSwapSel(), stages[i].GetTexSwapSel());

            GXSetTevColorIn(stage, stages[i].GetColorInA(), stages[i].GetColorInB(), stages[i].GetColorInC(), stages[i].GetColorInD());
            GXSetTevColorOp(stage, stages[i].GetColorOp(), stages[i].GetColorBias(), stages[i].GetColorScale(),
                            stages[i].IsColorClamp(), stages[i].GetColorOutReg());
            GXSetTevKColorSel(stage, stages[i].GetKColorSel());

            GXSetTevAlphaIn(stage, stages[i].GetAlphaInA(), stages[i].GetAlphaInB(), stages[i].GetAlphaInC(), stages[i].GetAlphaInD());
            GXSetTevAlphaOp(stage, stages[i].GetAlphaOp(), stages[i].GetAlphaBias(), stages[i].GetAlphaScale(),
                            stages[i].IsAlphaClamp(), stages[i].GetAlphaOutReg());
            GXSetTevKAlphaSel(stage, stages[i].GetKAlphaSel());

            GXIndTexMtxID matrix = stages[i].GetIndMtxSel();
            GXSetTevIndirect(stage, stages[i].GetIndStage(), stages[i].GetIndFormat(), stages[i].GetIndBiasSel(), matrix,
                             stages[i].GetIndWrapS(), stages[i].GetIndWrapT(), stages[i].IsIndAddPrev(),
                             stages[i].IsIndUtcLod(), stages[i].GetIndAlphaSel());

            if (GX_ITM_0 <= matrix && matrix <= GX_ITM_2) {
                isIndirectTransformUsed[matrix - 1] = true;
                hasIndirectTransform = true;
            }
        }

        useBaseColor = true;
    } else {
        /* build the simple set of stages */
        u8 stageCount = GX_TEVSTAGE0;

        if (mGXMemNum.texMap == 0) {
            /* no texture: base colour times the second material colour */
            GXTevStageID stage = static_cast<GXTevStageID>(stageCount);
            GXSetTevOrder(stage, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
            GXSetTevColorIn(stage, GX_CC_ZERO, GX_CC_C1, GX_CC_RASC, GX_CC_ZERO);
            GXSetTevAlphaIn(stage, GX_CA_ZERO, GX_CA_A1, GX_CA_RASA, GX_CA_ZERO);
            stageCount++;
            useBaseColor = true;
        } else {
            if (mGXMemNum.texMap == 1) {
                /* one texture: it chooses between the two material colours in the same stage */
                GXTevStageID stage = static_cast<GXTevStageID>(stageCount);
                GXSetTevOrder(stage, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
                GXSetTevColorIn(stage, GX_CC_C0, GX_CC_C1, GX_CC_TEXC, GX_CC_ZERO);
                GXSetTevAlphaIn(stage, GX_CA_A0, GX_CA_A1, GX_CA_TEXA, GX_CA_ZERO);
                stageCount++;
            } else {
                if (mGXMemNum.texMap == 2) {
                    /* two textures: take the first, then blend it with the second by one factor */
                    GXTevStageID stage;

                    stage = static_cast<GXTevStageID>(stageCount);
                    GXSetTevOrder(stage, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
                    GXSetTevColorIn(stage, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_TEXC);
                    GXSetTevAlphaIn(stage, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_TEXA);
                    stageCount++;

                    stage = static_cast<GXTevStageID>(stageCount);
                    GXSetTevOrder(stage, GX_TEXCOORD1, GX_TEXMAP1, GX_COLOR_NULL);
                    GXSetTevColorIn(stage, GX_CC_TEXC, GX_CC_CPREV, GX_CC_KONST, GX_CC_ZERO);
                    GXSetTevAlphaIn(stage, GX_CA_TEXA, GX_CA_APREV, GX_CA_KONST, GX_CA_ZERO);
                    GXSetTevKColorSel(stage, sBlendColor[0]);
                    GXSetTevKAlphaSel(stage, sBlendAlpha[0]);
                    stageCount++;
                } else {
                    /* more textures: add them up, each one times its own factor */
                    for (int i = 0; i < mGXMemNum.texMap; i++) {
                        GXTevStageID stage = static_cast<GXTevStageID>(stageCount);
                        GXSetTevOrder(stage, static_cast<GXTexCoordID>(i), static_cast<GXTexMapID>(i), GX_COLOR_NULL);

                        GXTevColorArg colorSum = i == 0 ? GX_CC_ZERO : GX_CC_CPREV;
                        GXTevAlphaArg alphaSum = i == 0 ? GX_CA_ZERO : GX_CA_APREV;
                        GXSetTevColorIn(stage, GX_CC_ZERO, GX_CC_TEXC, GX_CC_KONST, colorSum);
                        GXSetTevAlphaIn(stage, GX_CA_ZERO, GX_CA_TEXA, GX_CA_KONST, alphaSum);
                        GXSetTevKColorSel(stage, sBlendColor[i]);
                        GXSetTevKAlphaSel(stage, sBlendAlpha[i]);
                        stageCount++;
                    }
                }

                /* black and white as material colours would change nothing, so the stage is saved */
                if (mTevCols[TEVCOLOR_REG0] != sBlack || mTevCols[TEVCOLOR_REG1] != sWhite) {
                    GXTevStageID stage = static_cast<GXTevStageID>(stageCount);
                    GXSetTevOrder(stage, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR_NULL);
                    GXSetTevColorIn(stage, GX_CC_C0, GX_CC_C1, GX_CC_CPREV, GX_CC_ZERO);
                    GXSetTevAlphaIn(stage, GX_CA_A0, GX_CA_A1, GX_CA_APREV, GX_CA_ZERO);
                    stageCount++;
                }
            }

            if (useBaseColor) {
                GXTevStageID stage = static_cast<GXTevStageID>(stageCount);
                GXSetTevOrder(stage, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
                GXSetTevColorIn(stage, GX_CC_ZERO, GX_CC_CPREV, GX_CC_RASC, GX_CC_ZERO);
                GXSetTevAlphaIn(stage, GX_CA_ZERO, GX_CA_APREV, GX_CA_RASA, GX_CA_ZERO);
                stageCount++;
            }
        }

        /* the rest is the same for all these stages */
        const u8 finalCount = stageCount;
        for (u8 i = 0; i < finalCount; i++) {
            GXTevStageID stage = static_cast<GXTevStageID>(i);
            GXSetTevColorOp(stage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
            GXSetTevAlphaOp(stage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
            GXSetTevDirect(stage);
            GXSetTevSwapMode(stage, GX_TEV_SWAP0, GX_TEV_SWAP0);
        }
        GXSetNumTevStages(finalCount);
    }

    /* indirect textures: these bend the coordinates of other textures */
    if (hasIndirectTransform) {
        TexSRT *transforms = GetIndTexSRTAry();
        for (int i = 0; i < mGXMemNum.indSRT; i++) {
            if (isIndirectTransformUsed[i]) {
                Mtx23 matrix;
                CalcIndirectMatrix(matrix, transforms[i]);
                SetIndTexMtx(static_cast<GXIndTexMtxID>(i + 1), matrix);
            }
        }
    }

    GXSetNumIndStages(mGXMemNum.indStage);
    if (mGXMemNum.indStage) {
        IndirectStage *stages = GetIndirectStageAry();
        for (int i = 0; i < mGXMemNum.indStage; i++) {
            GXIndTexStageID stage = static_cast<GXIndTexStageID>(i);
            GXSetIndTexOrder(stage, stages[i].GetTexCoordGen(), stages[i].GetTexMap());
            GXSetIndTexCoordScale(stage, stages[i].GetScaleS(), stages[i].GetScaleT());
        }
    }

    /* which pixels are drawn at all, and how they mix with the picture behind them */
    if (IsAlphaCompareCap()) {
        AlphaCompare *compare = GetAlphaComparePtr();
        GXSetAlphaCompare(compare->GetComp0(), compare->GetRef0(), compare->GetOp(), compare->GetComp1(), compare->GetRef1());
    } else {
        GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
    }

    if (IsBlendModeCap()) {
        BlendMode *blend = GetBlendModePtr();
        GXSetBlendMode(blend->GetType(), blend->GetSrcFactor(), blend->GetDstFactor(), blend->GetOp());
    } else {
        GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_SET);
    }

    return useBaseColor && useVertexColor;
}
