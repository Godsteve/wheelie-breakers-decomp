/* Frees the definition of a particle: the keys of all its tracks and then itself. Track type 2 means key
 * frames; only those own memory. */
void BpcDef_DestroyParticle(BpcDef *self) {
    BpcCurveDef *corner;
    BpcCurveDef *colour;
    BpcCurveDef *uv;
    s32 cornerIndex;
    s32 colourIndex;
    s32 uvIndex;

    /* the four corners; one track has 0x80 bytes */
    corner = self->corners;
    cornerIndex = 0;
    do {
        if ((u32) corner->type == 2U) {
            BpcCurve_FreeKeys((BpcCurve *) corner);
        }
        cornerIndex += 1;
        corner = (BpcCurveDef *)((s8 *)corner + 0x80);
    } while (cornerIndex < 4);
    /* the four corner colours */
    colour = self->colours;
    colourIndex = 0;
    do {
        if ((u32) colour->type == 2U) {
            BpcCurve_FreeKeys((BpcCurve *) colour);
        }
        colourIndex += 1;
        colour = (BpcCurveDef *)((s8 *)colour + 0x80);
    } while (colourIndex < 4);
    /* the two tracks of the texture coordinates */
    uv = &self->uv0;
    uvIndex = 0;
    do {
        if ((u32) uv->type == 2U) {
            BpcCurve_FreeKeys((BpcCurve *) uv);
        }
        uvIndex += 1;
        uv = (BpcCurveDef *)((s8 *)uv + 0x80);
    } while (uvIndex < 2);
    /* transparency and transform */
    if ((u32) self->alpha.type == 2U) {
        BpcCurve_FreeKeys((BpcCurve *) &self->alpha);
    }
    if ((u32) self->position.type == 2U) {
        BpcCurve_FreeKeys((BpcCurve *) &self->position);
    }
    if ((u32) self->rotation.type == 2U) {
        BpcCurve_FreeKeys((BpcCurve *) &self->rotation);
    }
    if ((u32) self->scale.type == 2U) {
        BpcCurve_FreeKeys((BpcCurve *) &self->scale);
    }
    BpcDef_Free(self);
}
