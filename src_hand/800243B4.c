void BpcDevice_SetMatrix(void *renderer, s32 kind, f32 mtx[4][4]);
void GXSetProjection(f32 mtx[4][4], s32 type);
void GXGetCullMode(s32 *mode);
void GXSetCullMode(s32 mode);
void GXSetZMode(u8 compare, s32 func, u8 update);
void GXSetZCompLoc(u8 beforeTex);
void GXSetAlphaCompare(s32 comp0, u8 ref0, s32 op, s32 comp1, u8 ref1);
void GXSetBlendMode(s32 type, s32 srcFactor, s32 dstFactor, s32 op);
void GXSetNumTexGens(u8 count);
void GXSetTexCoordGen2(s32 coord, s32 func, s32 source, u32 mtx, u8 normalize, u32 postMtx);
void GXSetAlphaUpdate(u8 enable);
void GXSetVtxAttrFmt(s32 format, s32 attr, s32 count, s32 type, u8 frac);
void Effect_Draw(Effect *effect, void *renderer);

/* Draws all 2D effects collected for this frame. The same as EffectManager_Draw, but with an orthographic
 * projection. */
void EffectManager_Draw2D(EffectManager *self, f32 projMtx[4][4], Mtx34f *mtx) {
    f32 viewMtx[4][4];
    s32 cullMode;
    u32 i;
    s32 row;
    s32 column;

    /* Nothing to draw, so leave the graphics state alone. */
    if (self->drawCount2D == 0) {
        return;
    }
    /* The effect library wants a 4 x 4 matrix, so add the last row 0 0 0 1. */
    for (row = 0; row < 3; row++) {
        for (column = 0; column < 4; column++) {
            viewMtx[row][column] = mtx->m[row][column];
        }
    }
    viewMtx[3][0] = viewMtx[3][1] = viewMtx[3][2] = 0.0f;
    viewMtx[3][3] = 1.0f;
    BpcDevice_SetMatrix(self->renderer, 1, viewMtx);
    /* 1 = orthographic. */
    GXSetProjection(projMtx, 1);
    GXGetCullMode(&cullMode);
    GXSetCullMode(0);
    /* Test the depth but do not write it, because effects are see-through. */
    GXSetZMode(1, 3, 0);
    GXSetZCompLoc(0);
    GXSetAlphaCompare(7, 0, 1, 7, 0);
    GXSetBlendMode(0, 4, 5, 3);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(0, 1, 4, 0x3C, 0, 0x7D);
    GXSetTexCoordGen2(1, 1, 4, 0x3C, 0, 0x7D);
    GXSetTexCoordGen2(2, 1, 4, 0x3C, 0, 0x7D);
    GXSetTexCoordGen2(3, 1, 4, 0x3C, 0, 0x7D);
    GXSetTexCoordGen2(4, 1, 4, 0x3C, 0, 0x7D);
    GXSetTexCoordGen2(5, 1, 4, 0x3C, 0, 0x7D);
    GXSetTexCoordGen2(6, 1, 4, 0x3C, 0, 0x7D);
    GXSetTexCoordGen2(7, 1, 4, 0x3C, 0, 0x7D);
    GXSetAlphaUpdate(0);
    /* Vertex format 6 is the one used by the effects. */
    GXSetVtxAttrFmt(6, 9, 1, 4, 0);
    GXSetVtxAttrFmt(6, 10, 1, 4, 0);
    GXSetVtxAttrFmt(6, 11, 1, 5, 0);
    GXSetVtxAttrFmt(6, 13, 1, 4, 0);
    for (i = 0; i < self->drawCount2D; i++) {
        Effect_Draw(self->drawList2D[i], self->renderer);
    }
    /* Put the drawing state back. */
    GXSetAlphaUpdate(1);
    GXSetZMode(1, 3, 1);
    GXSetCullMode(cullMode);
}
