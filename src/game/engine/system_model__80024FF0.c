/* game/engine/system_model__80024FF0.c: Model_SetAlpha. Belongs to game/engine/system_model.c, kept apart because its declarations differ from its neighbours'. */
/* 80024FF0 size 0x1A8 proven: changes material colour alpha and blend state */
#include "wb/engine.h"

typedef struct GXColor { u8 r, g, b, a; } GXColor;
typedef struct CopiedMatAccess { u32 data[13]; } CopiedMatAccess;
typedef struct ScnMdl { u8 unk0[0xE8]; void *resMdl; } ScnMdl;
u32 GetResMatNumEntries__Q34nw4r3g3d6ResMdlCFv(void **resMdl);
void __ct__Q44nw4r3g3d6ScnMdl15CopiedMatAccessFPQ34nw4r3g3d6ScnMdlUl(CopiedMatAccess *self, ScnMdl *model, u32 index);
void *GetResMatPix__Q44nw4r3g3d6ScnMdl15CopiedMatAccessFb(CopiedMatAccess *self, s32 markDirty);
void *GetResMatChan__Q44nw4r3g3d6ScnMdl15CopiedMatAccessFb(CopiedMatAccess *self, s32 markDirty);
void GXSetChanMatColor__Q34nw4r3g3d10ResMatChanF12_GXChannelID8_GXColor(void **matChan, s32 channel, GXColor color);
void GXGetChanCtrl__Q34nw4r3g3d10ResMatChanCF12_GXChannelIDPUcP11_GXColorSrcP11_GXColorSrcP10_GXLightIDP12_GXDiffuseFnP9_GXAttnFn(void **matChan, s32 channel, u8 *enable, s32 *ambSource, s32 *matSource, s32 *lightMask, s32 *diffuseFn, s32 *attnFn);
void GXSetChanCtrl__Q34nw4r3g3d10ResMatChanF12_GXChannelIDUc11_GXColorSrc11_GXColorSrc10_GXLightID12_GXDiffuseFn9_GXAttnFn(void **matChan, s32 channel, u8 enable, s32 ambSource, s32 matSource, s32 lightMask, s32 diffuseFn, s32 attnFn);
void GXGetBlendMode__Q34nw4r3g3d9ResMatPixCFP12_GXBlendModeP14_GXBlendFactorP14_GXBlendFactorP10_GXLogicOp(void **matPix, s32 *type, s32 *srcFactor, s32 *dstFactor, s32 *op);
void GXSetBlendMode__Q34nw4r3g3d9ResMatPixF12_GXBlendMode14_GXBlendFactor14_GXBlendFactor10_GXLogicOp(void **matPix, s32 type, s32 srcFactor, s32 dstFactor, s32 op);
void GXSetZMode__Q34nw4r3g3d9ResMatPixFUc10_GXCompareUc(void **matPix, u8 compare, s32 func, u8 update);
void nw4r_g3d_ResMatPix_GXSetAlphaCompare(void **matPix, s32 comp0, u8 ref0, s32 op, s32 comp1, u8 ref1);
void DCStore__Q34nw4r3g3d9ResMatPixFb(void **matPix, s32 sync);

/* makes the whole model translucent through the alpha of its material colour */
void Model_SetAlpha(Model *self, u8 alpha) {
    CopiedMatAccess access;
    void *matChan;
    GXColor color;
    void *matPix;
    s32 blendType, blendSrc, blendDst, blendOp;
    u8 enable;
    s32 ambSource, matSource, lightMask, diffuseFn, attnFn;
    s32 type, srcFactor, dstFactor, op;
    void *resMdl = ((ScnMdl *)self->scnMdl)->resMdl;
    u32 count = GetResMatNumEntries__Q34nw4r3g3d6ResMdlCFv(&resMdl);
    u32 i;

    for (i = 0; i < count; i++) {
        __ct__Q44nw4r3g3d6ScnMdl15CopiedMatAccessFPQ34nw4r3g3d6ScnMdlUl(&access, self->scnMdl, i);
        matChan = GetResMatChan__Q44nw4r3g3d6ScnMdl15CopiedMatAccessFb(&access, 0);
        color.a = alpha;
        GXSetChanMatColor__Q34nw4r3g3d10ResMatChanF12_GXChannelID8_GXColor(&matChan, 2, color);
        matPix = GetResMatPix__Q44nw4r3g3d6ScnMdl15CopiedMatAccessFb(&access, 0);
        GXGetBlendMode__Q34nw4r3g3d9ResMatPixCFP12_GXBlendModeP14_GXBlendFactorP14_GXBlendFactorP10_GXLogicOp(&matPix, &blendType, &blendSrc, &blendDst, &blendOp);
        GXSetZMode__Q34nw4r3g3d9ResMatPixFUc10_GXCompareUc(&matPix, 1, 3, 0);
        if (blendType == 0) {
            GXSetBlendMode__Q34nw4r3g3d9ResMatPixF12_GXBlendMode14_GXBlendFactor14_GXBlendFactor10_GXLogicOp(&matPix, 1, 4, 5, 3);
        } else {
            GXGetChanCtrl__Q34nw4r3g3d10ResMatChanCF12_GXChannelIDPUcP11_GXColorSrcP11_GXColorSrcP10_GXLightIDP12_GXDiffuseFnP9_GXAttnFn(&matChan, 2, &enable, &ambSource, &matSource, &lightMask, &diffuseFn, &attnFn);
            matSource = 0;
            GXSetChanCtrl__Q34nw4r3g3d10ResMatChanF12_GXChannelIDUc11_GXColorSrc11_GXColorSrc10_GXLightID12_GXDiffuseFn9_GXAttnFn(&matChan, 4, enable, ambSource, matSource, lightMask, diffuseFn, attnFn);
            GXGetBlendMode__Q34nw4r3g3d9ResMatPixCFP12_GXBlendModeP14_GXBlendFactorP14_GXBlendFactorP10_GXLogicOp(&matPix, &type, &srcFactor, &dstFactor, &op);
            GXSetBlendMode__Q34nw4r3g3d9ResMatPixF12_GXBlendMode14_GXBlendFactor14_GXBlendFactor10_GXLogicOp(&matPix, type, 4, dstFactor, op);
        }
        nw4r_g3d_ResMatPix_GXSetAlphaCompare(&matPix, 7, 0, 0, 7, 0);
        DCStore__Q34nw4r3g3d9ResMatPixFb(&matPix, 0);
    }
}
