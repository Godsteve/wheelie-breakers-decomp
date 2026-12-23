/* lib/libs/middleware_particle_bpc_instance__801BE4F0.c: BpcParticle_Init. Belongs to lib/libs/middleware_particle_bpc_instance.c, kept apart because its declarations differ from its neighbours'. */
/* 801BE4F0 size 0x2BC likely: position in the library object order, behaviour and call structure */
#include "wb/libs.h"

#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4f.h"
s32 rand(void);
void *memcpy(void *dst, const void *src, u32 size);
void BpcMtx44_Identity(BpcMtx44 mtx);
void BpcNode_PushChild(BpcNode *self, BpcNode *child);
s32 BpcVec3Curve_Init(BpcTrack *self, const BpcTrackDef *def);

s32 BpcAlphaCurve_Init(BpcTrack *self, const BpcTrackDef *def);
s32 BpcVec4Curve_Init(BpcTrack *self, const BpcTrackDef *def);
s32 BpcUvCurve_Init(BpcTrack *self, const BpcTrackDef *def);

/* Prepares a running particle: life time, matrix at birth and the start of all its animated values (transform,
 * transparency, corners, colours, texture coordinates). Always returns BPC_OK. */
s32 BpcParticle_Init(BpcNode *self, BpcNode *parent, const BpcNodeDef *def) {
    s32 life;
    u32 i;

    self->flags &= ~(BPC_FINISHED | BPC_STOP_EMISSION);
    self->def = def;
    self->age = 0;
    /* life time of the parent, or the own one plus a random part */
    self->life = def->flags & BPC_DEF_PARENT_LIFE ? parent->life : BPC_RANDOM_TICKS(def->life, def->lifeRange);
    /* remember where the parent is now, with its rotation only if the flags need it */
    if (parent != NULL) {
        if (self->def->flags & BPC_DEF_INHERIT_MASK) {
            memcpy(self->birthMtx, parent->worldMtx, sizeof(BpcMtx44));
        } else {
            BpcMtx44_Identity(self->birthMtx);
            self->birthMtx[0][3] = parent->worldMtx[0][3];
            self->birthMtx[1][3] = parent->worldMtx[1][3];
            self->birthMtx[2][3] = parent->worldMtx[2][3];
            self->birthMtx[3][3] = parent->worldMtx[3][3];
        }
        BpcNode_PushChild(parent, self);
    }
    /* start the animated position, rotation and scale */
    BpcVec3Curve_Init(&self->position, &def->position);
    BpcVec3Curve_Init(&self->rotation, &def->rotation);
    BpcVec3Curve_Init(&self->scale, &def->scale);
    self->position.life = self->life;
    self->rotation.life = self->life;
    self->scale.life = self->life;
    /* not falling yet, no scale from the parent */
    self->fallSpeed.x = 0.0f;
    self->fallSpeed.y = 0.0f;
    self->fallSpeed.z = 0.0f;
    self->fall.x = 0.0f;
    self->fall.y = 0.0f;
    self->fall.z = 0.0f;
    self->parentScale.x = 1.0f;
    self->parentScale.y = 1.0f;
    self->parentScale.z = 1.0f;
    self->u.particle.vertexSize = sizeof(BpcQuadVertex);
    /* transparency only if the particle uses it */
    if (def->flags & BPC_DEF_ALPHA) {
        BpcAlphaCurve_Init(&self->u.particle.alpha, &def->alpha);
        self->u.particle.alpha.life = self->life;
    }
    life = self->life;
    /* the four corners; the surface looks along +z */
    for (i = 0; i < 4; i++) {
        BpcVec3Curve_Init(&self->u.particle.corners[i], &def->corners[i]);
        self->u.particle.corners[i].life = life;
        self->u.particle.vertices[i].normal.x = 0.0f;
        self->u.particle.vertices[i].normal.y = 0.0f;
        self->u.particle.vertices[i].normal.z = 1.0f;
    }
    /* one colour for the whole quad, or one for each corner */
    if (def->flags & BPC_DEF_ONE_COLOUR) {
        BpcVec4Curve_Init(&self->u.particle.colours[0], &def->colours[0]);
        self->u.particle.colours[0].life = life;
    } else {
        for (i = 0; i < 4; i++) {
            BpcVec4Curve_Init(&self->u.particle.colours[i], &def->colours[i]);
            self->u.particle.colours[i].life = life;
        }
    }
    /* two opposite corners of the part of the texture */
    if (def->flags & BPC_DEF_TEXTURE) {
        BpcUvCurve_Init(&self->u.particle.uv[0], &def->uv[0]);
        BpcUvCurve_Init(&self->u.particle.uv[1], &def->uv[1]);
        self->u.particle.uv[0].life = life;
        self->u.particle.uv[1].life = life;
    }
    return BPC_OK;
}
