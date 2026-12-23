/* lib/libs/middleware_particle_bpc_instance__801BE7AC.c: BpcParticle_Update. Belongs to lib/libs/middleware_particle_bpc_instance.c, kept apart because its declarations differ from its neighbours'. */
/* 801BE7AC size 0x748 likely: entry 1 of table 803B5E40 */
#include "wb/libs.h"

#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4f.h"

void BpcMtx44_Identity(BpcMtx44 mtx);
void PSMTXConcat(BpcMtx34 a, BpcMtx34 b, BpcMtx34 out);
void PSMTXScale(BpcMtx34 mtx, f32 x, f32 y, f32 z);
void PSMTXRotRad(BpcMtx34 mtx, char axis, f32 angle);
void PSMTXTrans(BpcMtx34 mtx, f32 x, f32 y, f32 z);
void BpcInstance_UpdateTransformCurves(BpcNode *self, s32 ticks);
void BpcAlphaCurve_Update(BpcTrack *self, s32 ticks);
void BpcUvCurve_Update(BpcTrack *self, s32 ticks);
void BpcVec3Curve_Update(BpcTrack *self, s32 ticks);
extern const s32 lbl_80262568[4]; /* colour -> vertex of the quad */

#define DEGREES(x) (0.017453292f * (x))
#define CLAMP(x, low, high) ((x) < (low) ? (low) : (x) > (high) ? (high) : (x))

static inline s32 BpcNode_Age(BpcNode *self, const BpcNodeDef *def, s32 ticks) {
    self->age += ticks;
    if ((def->flags & BPC_DEF_LIFE) && self->life - self->age < 0) {
        self->flags |= BPC_FINISHED;
        return 0;
    }
    return 1;
}

/* scale, then rotation around z, x, y, then translation */
static inline void BpcParticle_Transform(BpcNode *self) {
    BpcMtx44 local;
    BpcMtx44 rotation;
    f32 (*world)[4];

    BpcMtx44_Identity(rotation);
    BpcMtx44_Identity(local);
    PSMTXScale(local, self->scale.value.x, self->scale.value.y, self->scale.value.z);
    if (0.0f != self->rotation.value.z) {
        PSMTXRotRad(rotation, 'z', DEGREES(self->rotation.value.z));
        PSMTXConcat(rotation, local, local);
    }
    if (0.0f != self->rotation.value.x) {
        PSMTXRotRad(rotation, 'x', DEGREES(self->rotation.value.x));
        PSMTXConcat(rotation, local, local);
    }
    if (0.0f != self->rotation.value.y) {
        PSMTXRotRad(rotation, 'y', DEGREES(self->rotation.value.y));
        PSMTXConcat(rotation, local, local);
    }
    local[0][3] = self->position.value.x;
    local[1][3] = self->position.value.y;
    local[2][3] = self->position.value.z;
    world = self->worldMtx;
    PSMTXConcat(world, local, world);
    self->worldMtx[0][3] += self->fall.x;
    self->worldMtx[1][3] += self->fall.y;
    self->worldMtx[2][3] += self->fall.z;
}

/* turned to the camera later: only the position counts */
static inline void BpcParticle_Translate(BpcNode *self) {
    BpcMtx44 local;

    BpcMtx44_Identity(local);
    PSMTXTrans(local, self->position.value.x, self->position.value.y, self->position.value.z);
    PSMTXConcat(self->worldMtx, local, self->worldMtx);
    self->worldMtx[0][3] += self->fall.x;
    self->worldMtx[1][3] += self->fall.y;
    self->worldMtx[2][3] += self->fall.z;
}

static inline void BpcVec4_ClampColour(BpcVec4 *colour) {
    colour->x = CLAMP(colour->x, 0.0f, 255.0f);
    colour->y = CLAMP(colour->y, 0.0f, 255.0f);
    colour->z = CLAMP(colour->z, 0.0f, 255.0f);
    colour->w = CLAMP(colour->w, 0.0f, 255.0f);
}

static inline BpcColour BpcParticle_GetColour(BpcNode *self, const BpcNodeDef *def, const BpcVec4 *value) {
    BpcColour colour;
    f32 fade;
    f32 alpha = self->u.particle.alpha.value.x;
    u32 source = def->blendSource;
    u32 dest = def->blendDest;

    fade = 1.0f;
    if (source == 1 && dest == 1) {
        fade = alpha * value->w / 255.0f;
    } else if (source == 1 && dest == 3) {
        fade = alpha * value->w / 255.0f;
    } else if (source == 0 && dest == 3) {
        fade = alpha * value->w / 255.0f;
    } else if (source == 6 && dest == 1) {
        fade = alpha * value->w / 255.0f;
    }
    colour.r = value->x * fade;
    colour.g = value->y * fade;
    colour.b = value->z * fade;
    colour.a = value->w * alpha;
    return colour;
}

static inline s32 BpcNode_HasAlpha(const BpcNode *self) {
    return (self->def->flags & BPC_DEF_ALPHA) != 0;
}

#define VERTEX_UV(k) ((BpcQuadVertex *) ((u8 *) vertices + vertexSize * (k)))->uv

static inline void BpcParticle_UpdateUv(BpcNode *self, const BpcNodeDef *def, s32 vertexSize, s32 ticks) {
    if (def->flags & BPC_DEF_TEXTURE) {
        BpcQuadVertex *vertices;

        BpcUvCurve_Update(&self->u.particle.uv[0], ticks);
        BpcUvCurve_Update(&self->u.particle.uv[1], ticks);
        vertices = self->u.particle.vertices;
        self->u.particle.vertices[0].uv.x = self->u.particle.uv[0].value.x;
        self->u.particle.vertices[0].uv.y = self->u.particle.uv[0].value.y;
        VERTEX_UV(2).x = self->u.particle.uv[1].value.x;
        VERTEX_UV(2).y = self->u.particle.uv[0].value.y;
        VERTEX_UV(1).x = self->u.particle.uv[0].value.x;
        VERTEX_UV(1).y = self->u.particle.uv[1].value.y;
        VERTEX_UV(3).x = self->u.particle.uv[1].value.x;
        VERTEX_UV(3).y = self->u.particle.uv[1].value.y;
    }
}

/* Advances a particle by the given ticks: age, transform, transparency, corners, colours and texture
 * coordinates. Then it puts the particle on the drawing list of the effect, if there is room. */
void BpcParticle_Update(BpcNode *effect, BpcNode *self, s32 ticks) {
    const BpcNodeDef *def = self->def;
    s32 vertexSize = self->u.particle.vertexSize;
    u32 i;
    s32 hasAlpha;

    /* stop here when the life time is over */
    if (!BpcNode_Age(self, def, ticks)) {
        return;
    }
    hasAlpha = BpcNode_HasAlpha(self);
    BpcInstance_UpdateTransformCurves(self, ticks);
    if (hasAlpha) {
        BpcAlphaCurve_Update(&self->u.particle.alpha, ticks);
    }
    /* transparency stays in 0..1; without it the particle is opaque */
    self->u.particle.alpha.value.x = hasAlpha == 1 ? CLAMP(self->u.particle.alpha.value.x, 0.0f, 1.0f) : 1.0f;
    /* a picture that turns to the camera gets its rotation later, when it is drawn */
    if (!(def->flags & BPC_DEF_BILLBOARD) && !(def->flags & BPC_DEF_BILLBOARD_AXIS)) {
        BpcParticle_Transform(self);
    } else {
        BpcParticle_Translate(self);
    }
    for (i = 0; i < 4; i++) {
        BpcVec3Curve_Update(&self->u.particle.corners[i], ticks);
    }
    /* one colour is copied to all four vertices */
    if (def->flags & BPC_DEF_ONE_COLOUR) {
        BpcColour colour;

        BpcVec3Curve_Update(&self->u.particle.colours[0], ticks);
        BpcVec4_ClampColour(&self->u.particle.colours[0].value);
        colour = BpcParticle_GetColour(self, def, &self->u.particle.colours[0].value);
        self->u.particle.vertices[0].colour = colour;
        self->u.particle.vertices[2].colour = colour;
        self->u.particle.vertices[1].colour = colour;
        self->u.particle.vertices[3].colour = colour;
    } else {
        for (i = 0; i < 4; i++) {
            BpcVec4 *value;

            BpcVec3Curve_Update(&self->u.particle.colours[i], ticks);
            value = &self->u.particle.colours[i].value;
            BpcVec4_ClampColour(value);
            /* the vertices are in strip order, so the table (0, 2, 1, 3) gives the vertex of each colour */
            self->u.particle.vertices[lbl_80262568[i]].colour =
                BpcParticle_GetColour(self, def, &self->u.particle.colours[i].value);
        }
    }
    BpcParticle_UpdateUv(self, def, vertexSize, ticks);
    /* at most 236 particles are drawn for one effect */
    if (effect->u.group.drawCount < BPC_DRAW_MAX) {
        effect->u.group.drawList[effect->u.group.drawCount] = self;
        effect->u.group.drawCount++;
    }
}
