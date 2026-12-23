/* game/engine/system_screen_filter__800222E8.c: ScreenFilter_DrawOutline. Belongs to game/engine/system_screen_filter.c, kept apart because its declarations differ from its neighbours'. */
/* 800222E8 size 0x67C tested: copies the frame alpha (format 0x27, A8), samples it three times with 1 pixel shifts and draws the difference | live: off: outlines vanish */
#include "wb/engine.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/vec_r3a.h"
extern "C" {
typedef f32 Mtx44[4][4];
struct FilterColor { u8 r, g, b, a; };
struct OutlineTexture {
    u16 width; /* 0x0 */
    u16 height; /* 0x2 */
    void *data; /* 0x4 */
    s32 thickness; /* 0x8, distance of the samples in pixels */
    FilterColor color; /* 0xC */
};
struct ScreenFilterView {
    OutlineTexture *outline; /* 0x00 */
};
extern "C" {
void GXGetCullMode(s32 *mode);
void GXSetCullMode(s32 mode);
void C_MTXOrtho(Mtx44 mtx, f32 top, f32 bottom, f32 left, f32 right, f32 nearZ, f32 farZ);
void GXSetProjection(const Mtx44 mtx, s32 type);
void Mtx34_ctor(MTX34 *self);
void Mtx34_dtor(MTX34 *self, s16 inCharge);
void Mtx34_Identity(MTX34 *self);
void GXLoadPosMtxImm(const MTX34 *mtx, u32 id);
void GXSetCurrentMtx(u32 id);
void GXClearVtxDesc(void);
void GXSetVtxDesc(s32 attr, s32 type);
void GXSetVtxAttrFmt(s32 format, s32 attr, s32 count, s32 type, u8 frac);
void GXSetNumChans(u8 count);
void GXSetNumTexGens(u8 count);
void GXSetNumTevStages(u8 count);
void GXSetNumIndStages(u8 count);
void GXSetChanCtrl(s32 channel, u8 enable, s32 ambSrc, s32 matSrc, u32 lightMask, s32 diffuse, s32 attn);
void GXSetTexCoordGen2(s32 coord, s32 func, s32 src, u32 mtx, u8 normalize, u32 postMtx);
void GXSetTevOrder(s32 stage, s32 coord, s32 map, s32 color);
void GXSetTevColorIn(s32 stage, s32 a, s32 b, s32 c, s32 d);
void GXSetTevColorOp(s32 stage, s32 op, s32 bias, s32 scale, u8 clamp, s32 out);
void GXSetTevAlphaIn(s32 stage, s32 a, s32 b, s32 c, s32 d);
void GXSetTevAlphaOp(s32 stage, s32 op, s32 bias, s32 scale, u8 clamp, s32 out);
void GXSetZMode(u8 enable, s32 func, u8 update);
void GXSetBlendMode(s32 type, s32 src, s32 dst, s32 op);
void GXBegin(s32 type, s32 format, u16 count);
void GXInitTexObjFilter(void *texObj, s32 minFilter, s32 magFilter);
void GXLoadTexObj(void *texObj, s32 map);
void GXSetTexCopySrc(u16 x, u16 y, u16 width, u16 height);
void GXSetTexCopyDst(u16 width, u16 height, s32 format, u8 mipmap);
void GXCopyTex(void *dst, u8 clear);
void GXInitTexObj(void *obj, void *data, u16 width, u16 height, s32 format, s32 wrapS, s32 wrapT, u8 mipmap);
void GXInitTexObjLOD(void *obj, s32 minFilter, s32 magFilter, f32 minLod, f32 maxLod, f32 lodBias, u8 biasClamp, u8 edgeLod, s32 anisotropy);
void GXPixModeSync(void);
void GXInvalidateTexAll(void);
void PSMTXIdentity(MTX34 *mtx);
void GXLoadTexMtxImm(const MTX34 *mtx, u32 id, s32 type);
void GXSetTevColor(s32 reg, FilterColor color);
void GXSetAlphaCompare(s32 func0, u8 ref0, s32 op, s32 func1, u8 ref1);
void GXSetZCompLoc(u8 beforeTex);
void *__register_global_object(void *object, void *destructor, void *registration);
void __dt__Q34nw4r2ut5ColorFv(void *self, s16 inCharge);
extern s8 lbl_803B1ED8; /* the static colour below is made */
extern FilterColor lbl_803B1EDC;
extern void *lbl_802A67F0[3];
}
/* Outline of everything that wrote alpha: the alpha of the picture is sampled three times, shifted by some pixels, and the
   difference is drawn in the outline colour. */
void ScreenFilter_DrawOutline(ScreenFilterView *self) {
    u32 texObj[8];
    Mtx44 projection;
    MTX34 mtx;
    MTX34 shiftX, shiftY;
    s32 cullMode;

    GXGetCullMode(&cullMode);
    GXSetCullMode(0);
    GXSetTexCopySrc(0, 0, self->outline->width, self->outline->height);
    GXSetTexCopyDst(self->outline->width, self->outline->height, 0x27, 0);
    GXCopyTex(self->outline->data, 0);
    GXInitTexObj(texObj, self->outline->data, self->outline->width, self->outline->height, 1, 0, 0, 0);
    GXInitTexObjLOD(texObj, 0, 0, 0.0f, 0.0f, 0.0f, 0, 0, 0);
    GXPixModeSync();
    GXInvalidateTexAll();
    GXLoadTexObj(texObj, 0);
    f32 screenWidth = self->outline->width;
    f32 screenHeight = self->outline->height;
    C_MTXOrtho(projection, 0.0f, screenHeight, 0.0f, screenWidth, 0.0f, 1.0f);
    GXSetProjection(projection, 1);
    Mtx34_ctor(&mtx);
    Mtx34_Identity(&mtx);
    GXLoadPosMtxImm(&mtx, 0);
    GXSetCurrentMtx(0);
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxDesc(13, 1);
    GXSetVtxAttrFmt(7, 9, 1, 4, 0);
    GXSetVtxAttrFmt(7, 13, 1, 0, 0);
    GXSetNumChans(0);
    GXSetNumTexGens(3);
    GXSetNumTevStages(3);
    GXSetNumIndStages(0);
    GXSetChanCtrl(4, 0, 0, 0, 0, 0, 2);
    GXSetChanCtrl(5, 0, 0, 0, 0, 0, 2);
    PSMTXIdentity(&shiftX);
    shiftX.m[0][3] = (f32)self->outline->thickness / self->outline->width;
    GXLoadTexMtxImm(&shiftX, 30, 1);
    PSMTXIdentity(&shiftY);
    shiftY.m[1][3] = (f32)self->outline->thickness / self->outline->height;
    GXLoadTexMtxImm(&shiftY, 33, 1);
    GXSetTexCoordGen2(0, 1, 4, 60, 0, 125);
    GXSetTexCoordGen2(1, 1, 4, 30, 0, 125);
    GXSetTexCoordGen2(2, 1, 4, 33, 0, 125);
    if (!lbl_803B1ED8) {
        *(s32 *)&lbl_803B1EDC = 1;
        __register_global_object(&lbl_803B1EDC, (void *)__dt__Q34nw4r2ut5ColorFv, lbl_802A67F0);
        lbl_803B1ED8 = 1;
    }
    GXSetTevColor(2, self->outline->color);
    GXSetTevColor(3, lbl_803B1EDC);
    GXSetTevOrder(0, 0, 0, 0xFF);
    GXSetTevColorIn(0, 15, 15, 15, 15);
    GXSetTevColorOp(0, 0, 0, 0, 1, 0);
    GXSetTevAlphaIn(0, 7, 7, 7, 4);
    GXSetTevAlphaOp(0, 0, 0, 0, 1, 1);
    GXSetTevOrder(1, 1, 0, 0xFF);
    GXSetTevColorIn(1, 15, 15, 15, 15);
    GXSetTevColorOp(1, 0, 0, 0, 1, 0);
    GXSetTevAlphaIn(1, 4, 1, 3, 7);
    GXSetTevAlphaOp(1, 15, 0, 0, 1, 0);
    GXSetTevOrder(2, 2, 0, 0xFF);
    GXSetTevColorIn(2, 15, 15, 15, 4);
    GXSetTevColorOp(2, 0, 0, 0, 1, 0);
    GXSetTevAlphaIn(2, 4, 1, 0, 2);
    GXSetTevAlphaOp(2, 15, 0, 0, 0, 0);
    GXSetAlphaCompare(2, self->outline->color.a, 1, 0, 0);
    GXSetZMode(1, 7, 0);
    GXSetZCompLoc(0);
    GXSetBlendMode(1, 4, 5, 3);
    GXBegin(0x80, 7, 4);
    GXPosition3f32(0.0f, 0.0f, 0.0f);
    GXTexCoord2u8(0, 0);
    GXPosition3f32(self->outline->width, 0.0f, 0.0f);
    GXTexCoord2u8(1, 0);
    GXPosition3f32(self->outline->width, self->outline->height, 0.0f);
    GXTexCoord2u8(1, 1);
    GXPosition3f32(0.0f, self->outline->height, 0.0f);
    GXTexCoord2u8(0, 1);
    GXSetCullMode(cullMode);
    GXSetZMode(1, 3, 1);
    GXSetZCompLoc(1);
    GXSetAlphaCompare(7, 0, 1, 7, 0);
    GXSetBlendMode(0, 4, 5, 3);
    Mtx34_dtor(&mtx, -1);
}
}
#pragma cplusplus reset
