/* game/engine/lwgraphics__80016FF8.c: CLwGraphics_ClearZ. Belongs to game/engine/lwgraphics.c, kept apart because its declarations differ from its neighbours'. */
/* 80016FF8 size 0x2DC likely: full-screen quad between scene layer groups, resets depth | live: ran only where expected */
#include "wb/engine.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/vec_r3a.h"
extern "C" {
typedef f32 Mtx44[4][4];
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
struct Graphics {
    u8 unk0[0x1A];
    u16 fbWidth; /* 0x1A */
    u16 xfbHeight; /* 0x1C */
};
extern "C" {
void GXSetColorUpdate(u8 enable);
void GXSetAlphaUpdate(u8 enable);
void GXSetAlphaCompare(s32 func0, u8 ref0, s32 op, s32 func1, u8 ref1);
}
/* sets the depth buffer of the whole screen to the far end, without touching the picture */
void CLwGraphics_ClearZ(Graphics *self) {
    Mtx44 projection;
    MTX34 mtx;
    s32 cullMode;

    GXSetZMode(1, 7, 1);
    GXSetColorUpdate(0);
    GXSetAlphaUpdate(0);
    GXGetCullMode(&cullMode);
    GXSetCullMode(0);
    f32 width = self->fbWidth;
    f32 height = self->xfbHeight;
    C_MTXOrtho(projection, 0.0f, height, 0.0f, width, 0.0f, 1.0f);
    GXSetProjection(projection, 1);
    Mtx34_ctor(&mtx);
    Mtx34_Identity(&mtx);
    GXLoadPosMtxImm(&mtx, 0);
    GXSetCurrentMtx(0);
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxAttrFmt(6, 9, 1, 4, 0);
    GXSetNumChans(1);
    GXSetNumTexGens(0);
    GXSetNumTevStages(1);
    GXSetNumIndStages(0);
    GXSetChanCtrl(4, 0, 0, 0, 0, 0, 2);
    GXSetChanCtrl(5, 0, 0, 0, 0, 0, 2);
    GXSetTevOrder(0, 0xFF, 0xFF, 6);
    GXSetTevColorIn(0, 15, 15, 15, 15);
    GXSetTevColorOp(0, 0, 0, 0, 1, 0);
    GXSetTevAlphaIn(0, 7, 7, 7, 7);
    GXSetTevAlphaOp(0, 0, 0, 0, 1, 0);
    GXSetAlphaCompare(7, 0, 1, 0, 0);
    GXSetBlendMode(0, 4, 5, 3);
    GXBegin(0x80, 6, 4);
    GXPosition3f32(0.0f, 0.0f, -0.9999999f);
    GXPosition3f32(self->fbWidth, 0.0f, -0.9999999f);
    GXPosition3f32(self->fbWidth, self->xfbHeight, -0.9999999f);
    GXPosition3f32(0.0f, self->xfbHeight, -0.9999999f);
    GXSetCullMode(cullMode);
    GXSetZMode(1, 3, 1);
    GXSetColorUpdate(1);
    GXSetAlphaUpdate(1);
    Mtx34_dtor(&mtx, -1);
}
}
#pragma cplusplus reset
