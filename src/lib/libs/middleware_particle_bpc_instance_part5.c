/* lib/libs/middleware_particle_bpc_instance_part5.c  0x801BEEF4-0x801BF694. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"


/* 801BEEF4 size 0x7A0 likely: builds quad, table 803B5EBC */
#pragma push
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4f.h"

void *memcpy(void *dst, const void *src, u32 size);
void BpcMtx44_Identity(BpcMtx44 mtx);
s32 BpcDevice_GetMatrix(BpcViewSlot *view, s32 which, BpcMtx44 out);
s32 BpcDevice_SetMatrix(BpcViewSlot *view, s32 which, BpcMtx44 mtx);
s32 BpcDevice_DrawQuad(BpcViewSlot *view, BpcQuadVertex *vertices, s32 light);
void BpcTexture_Bind(BpcViewSlot *view, BpcTexture *texture);
void BpcDevice_SetNoTextureTev(BpcViewSlot *view, BpcTexture *texture);
void BpcDevice_SetNoTextureTev2(void);
void PSMTXConcat(BpcMtx44 a, BpcMtx44 b, BpcMtx44 out);
void PSMTXScale(BpcMtx44 mtx, f32 x, f32 y, f32 z);
void PSMTXRotRad(BpcMtx44 mtx, char axis, f32 angle);
void PSMTXRotAxisRad(BpcMtx44 mtx, const BpcVec4 *axis, f32 angle);
u32 PSMTXInverse(BpcMtx44 src, BpcMtx44 inverse);
void PSVECSubtract(const BpcVec4 *a, const BpcVec4 *b, BpcVec4 *out);
void PSVECNormalize(const BpcVec4 *src, BpcVec4 *dst);
f32 PSVECMag(const BpcVec4 *v);
f32 PSVECDotProduct(const BpcVec4 *a, const BpcVec4 *b);
void PSVECCrossProduct(const BpcVec4 *a, const BpcVec4 *b, BpcVec4 *out);
void GXSetBlendMode(s32 type, u32 source, u32 dest, s32 logic);
extern const s32 lbl_80262578[4]; /* corner -> vertex of the quad */

#define DEGREES(x) (0.017453292f * (x))
#define PI 3.1415927f
/* first terms of the series */
#define ACOS(x) (1.5707964f - ((x) + (x) * (x) * (x) / 6.0f + 3.0f * (x) * (x) * (x) * (x) * (x) / 40.0f))
#define NORMALIZE(v) \
    if (0.0f != (v).x || 0.0f != (v).y || 0.0f != (v).z) { \
        PSVECNormalize(&(v), &(v)); \
    }
#define DOT(v, a, b, c) ((v).x * (a) + (v).y * (b) + (v).z * (c))

/* the position of the vertex that belongs to one corner */
#define CORNER_POSITION(corner) ((BpcVec3 *) ((u8 *) vertices + vertexSize * lbl_80262578[corner]))

/* Draws one particle as a quad. It builds the model matrix, turned to the camera if the flags ask for it, then
 * sets blending, light and texture and sends the four vertices. scale is an extra scale of the whole effect,
 * slot is not used. */
void BpcParticle_Draw(BpcViewSlot *view, BpcNode *self, BpcTexture **textures, u32 slot, const BpcVec4 *scale) {
    const BpcNodeDef *def = self->def;
    s32 vertexSize = self->u.particle.vertexSize;
    s32 light;
    BpcMtx44 modelMtx;
    BpcMtx44 mtx;
    BpcMtx44 viewMtx;

    BpcMtx44_Identity(mtx);
    memcpy(modelMtx, self->worldMtx, sizeof(BpcMtx44));
    /* the quad always faces the camera; only its roll and scale are its own */
    if (def->flags & BPC_DEF_BILLBOARD) {
        BpcNode *parent = self->parent;
        BpcMtx44 localMtx;
        f32 roll;

        BpcMtx44_Identity(localMtx);
        PSMTXScale(localMtx, self->scale.value.x * self->parentScale.x, self->scale.value.y * self->parentScale.y, self->scale.value.z * self->parentScale.z);
        /* the roll of the parent can be added */
        roll = self->rotation.value.z;
        if (def->flags & BPC_DEF_PARENT_ROLL) {
            roll += parent->rotation.value.z;
        }
        PSMTXRotRad(mtx, 'z', DEGREES(roll));
        PSMTXConcat(mtx, localMtx, localMtx);
        BpcDevice_GetMatrix(view, 1, viewMtx);
        /* the transposed rotation of the view matrix turns the quad to the camera */
        modelMtx[0][0] = viewMtx[0][0];
        modelMtx[1][0] = viewMtx[0][1];
        modelMtx[2][0] = viewMtx[0][2];
        modelMtx[0][1] = viewMtx[1][0];
        modelMtx[1][1] = viewMtx[1][1];
        modelMtx[2][1] = viewMtx[1][2];
        modelMtx[0][2] = viewMtx[2][0];
        modelMtx[1][2] = viewMtx[2][1];
        modelMtx[2][2] = viewMtx[2][2];
        PSMTXConcat(modelMtx, localMtx, modelMtx);
    /* the quad turns to the camera only around its own y axis */
    } else if (def->flags & BPC_DEF_BILLBOARD_AXIS) {
        BpcMtx44 localMtx;
        BpcVec4 direction;
        BpcVec4 normal;
        BpcVec4 axis;
        BpcVec2 length;
        f32 angle;

        BpcMtx44_Identity(localMtx);
        PSMTXScale(localMtx, self->scale.value.x, self->scale.value.y, self->scale.value.z);
        /* own scale and rotation, in the order z, x, y */
        if (0.0f != self->rotation.value.z) {
            PSMTXRotRad(mtx, 'z', DEGREES(self->rotation.value.z));
            PSMTXConcat(mtx, localMtx, localMtx);
        }
        if (0.0f != self->rotation.value.x) {
            PSMTXRotRad(mtx, 'x', DEGREES(self->rotation.value.x));
            PSMTXConcat(mtx, localMtx, localMtx);
        }
        if (0.0f != self->rotation.value.y) {
            PSMTXRotRad(mtx, 'y', DEGREES(self->rotation.value.y));
            PSMTXConcat(mtx, localMtx, localMtx);
        }
        PSMTXConcat(modelMtx, localMtx, mtx);
        /* front direction of the quad, in its own axes */
        axis.x = mtx[0][2];
        axis.y = mtx[1][2];
        axis.z = mtx[2][2];
        NORMALIZE(axis);
        normal.x = DOT(axis, mtx[0][0], mtx[1][0], mtx[2][0]);
        normal.y = DOT(axis, mtx[0][1], mtx[1][1], mtx[2][1]);
        normal.z = DOT(axis, mtx[0][2], mtx[1][2], mtx[2][2]);
        NORMALIZE(normal);
        BpcDevice_GetMatrix(view, 1, viewMtx);
        /* direction from the quad to the camera */
        PSMTXInverse(viewMtx, viewMtx);
        axis.x = viewMtx[0][3] - mtx[0][3];
        axis.y = viewMtx[1][3] - mtx[1][3];
        axis.z = viewMtx[2][3] - mtx[2][3];
        NORMALIZE(axis);
        /* the same direction in the axes of the quad, without its height */
        direction.x = mtx[0][0];
        direction.y = mtx[1][0];
        direction.z = mtx[2][0];
        length.x = PSVECMag(&direction);
        direction.x = mtx[0][2];
        direction.y = mtx[1][2];
        direction.z = mtx[2][2];
        length.y = PSVECMag(&direction);
        if (0.0f != length.x) {
            direction.x = DOT(axis, mtx[0][0], mtx[1][0], mtx[2][0]) / length.x;
        }
        if (0.0f != length.y) {
            direction.z = DOT(axis, mtx[0][2], mtx[1][2], mtx[2][2]) / length.y;
        }
        direction.y = 0.0f;
        /* y is 0 here */
        if (0.0f != direction.x || 0.0f != direction.z) {
            PSVECNormalize(&direction, &direction);
        }
        /* angle between the front and the camera; the cross product shows to which side */
        angle = ACOS(PSVECDotProduct(&normal, &direction));
        PSVECCrossProduct(&normal, &direction, &axis);
        if (axis.y < 0.0f) {
            angle -= 2.0f * (angle - PI);
        }
        axis.x = localMtx[0][1];
        axis.y = localMtx[1][1];
        axis.z = localMtx[2][1];
        NORMALIZE(axis);
        /* turn by this angle around the y axis */
        PSMTXRotAxisRad(mtx, &axis, angle);
        PSMTXConcat(mtx, localMtx, localMtx);
        PSMTXConcat(modelMtx, localMtx, modelMtx);
    }

    BpcMtx44_Identity(mtx);
    /* scale of the whole effect, then from world to camera */
    PSMTXScale(mtx, scale->x, scale->y, scale->z);
    PSMTXConcat(mtx, modelMtx, modelMtx);
    PSMTXConcat(view->viewMtx, modelMtx, modelMtx);
    BpcDevice_SetMatrix(view, 2, modelMtx);
    {
        BpcQuadVertex *vertices = self->u.particle.vertices;
        s32 i;

        for (i = 0; i < 4; i++) {
            /* copy the animated corners into the vertices */
            CORNER_POSITION(i)->x = self->u.particle.corners[i].value.x;
            CORNER_POSITION(i)->y = self->u.particle.corners[i].value.y;
            CORNER_POSITION(i)->z = self->u.particle.corners[i].value.z;
        }
    }
    GXSetBlendMode(1, def->blendSource, def->blendDest, 0);

    /* light from one side, from both sides, or none */
    if (def->flags & BPC_DEF_LIGHT) {
        light = 1;
    } else if (def->flags & BPC_DEF_LIGHT_TWO_SIDED) {
        BpcMtx44 cameraMtx;

        BpcDevice_GetMatrix(view, 1, cameraMtx);
        PSMTXInverse(cameraMtx, cameraMtx);
        PSVECSubtract((BpcVec4 *) &cameraMtx[3], (BpcVec4 *) &modelMtx[3], (BpcVec4 *) &cameraMtx[3]);
        /* seen from behind: turn the normals around, so that the back is lit too */
        if (PSVECDotProduct((BpcVec4 *) &cameraMtx[3], (BpcVec4 *) &modelMtx[2]) < 0.0f) {
            self->u.particle.vertices[0].normal.z = -1.0f;
            self->u.particle.vertices[1].normal.z = -1.0f;
            self->u.particle.vertices[2].normal.z = -1.0f;
            self->u.particle.vertices[3].normal.z = -1.0f;
        } else {
            self->u.particle.vertices[0].normal.z = 1.0f;
            self->u.particle.vertices[1].normal.z = 1.0f;
            self->u.particle.vertices[2].normal.z = 1.0f;
            self->u.particle.vertices[3].normal.z = 1.0f;
        }
        light = 1;
    } else {
        light = 0;
    }
    /* draw with or without a texture */
    if (def->flags & BPC_DEF_TEXTURE) {
        BpcTexture_Bind(view, textures[def->texture]);
        BpcDevice_DrawQuad(view, self->u.particle.vertices, light);
        BpcDevice_SetNoTextureTev(view, textures[def->texture]);
    } else {
        BpcDevice_SetNoTextureTev2();
        BpcDevice_DrawQuad(view, self->u.particle.vertices, light);
    }
}
#pragma pop
