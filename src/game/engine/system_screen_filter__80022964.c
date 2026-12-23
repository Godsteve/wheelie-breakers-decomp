/* game/engine/system_screen_filter__80022964.c: ScreenFilter_FillRect. Belongs to game/engine/system_screen_filter.c, kept apart because its declarations differ from its neighbours'. */
/* 80022964 size 0x2EC proven: one-colour quad */
#include "wb/engine.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/vec_r3a.h"
extern "C" {
typedef f32 Mtx44[4][4];
struct FilterColor { u8 r, g, b, a; };
struct ScreenSize { u16 width; u16 height; };
struct CaptureTexture { u16 width; u16 height; u8 unk4[0x4]; void *texObj; };
struct ScreenFilterView {
    ScreenSize *screen; /* 0x00 */
    CaptureTexture *capture; /* 0x04 */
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
}
/* one rectangle of one colour, in screen coordinates */
void ScreenFilter_FillRect(ScreenFilterView *self, FilterColor color, f32 left, f32 right, f32 top, f32 bottom) {
    Mtx44 projection;
    MTX34 mtx;
    s32 cullMode;

    GXGetCullMode(&cullMode);
    GXSetCullMode(0);
    f32 screenWidth = self->screen->width;
    f32 screenHeight = self->screen->height;
    C_MTXOrtho(projection, 0.0f, screenHeight, 0.0f, screenWidth, 0.0f, 1.0f);
    GXSetProjection(projection, 1);
    Mtx34_ctor(&mtx);
    Mtx34_Identity(&mtx);
    GXLoadPosMtxImm(&mtx, 0);
    GXSetCurrentMtx(0);
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxDesc(11, 1);
    GXSetVtxAttrFmt(6, 9, 1, 4, 0);
    GXSetVtxAttrFmt(6, 11, 1, 5, 0);
    GXSetNumChans(1);
    GXSetNumTexGens(0);
    GXSetNumTevStages(1);
    GXSetNumIndStages(0);
    GXSetChanCtrl(4, 1, 1, 1, 0, 0, 2);
    GXSetTevOrder(0, 0xFF, 0xFF, 4);
    GXSetTevColorIn(0, 10, 15, 15, 15);
    GXSetTevColorOp(0, 0, 0, 0, 1, 0);
    GXSetTevAlphaIn(0, 5, 7, 7, 7);
    GXSetTevAlphaOp(0, 0, 0, 0, 1, 0);
    GXSetZMode(1, 7, 0);
    GXSetBlendMode(1, 4, 5, 3);
    GXBegin(0x80, 6, 4);
    u8 r = color.r;
    u8 g = color.g;
    u8 b = color.b;
    u8 a = color.a;
    GXPosition3f32(left, top, -0.9999f);
    GXColor4u8(r, g, b, a);
    GXPosition3f32(right, top, -0.9999f);
    GXColor4u8(r, g, b, a);
    GXPosition3f32(right, bottom, -0.9999f);
    GXColor4u8(r, g, b, a);
    GXPosition3f32(left, bottom, -0.9999f);
    GXColor4u8(r, g, b, a);
    Mtx34_dtor(&mtx, -1);
}
}
#pragma cplusplus reset
