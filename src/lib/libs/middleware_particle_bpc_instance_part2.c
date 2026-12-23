/* lib/libs/middleware_particle_bpc_instance_part2.c  0x801BD604-0x801BDC00. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"


/* 801BD604 size 0x34 likely: position in the library object order, behaviour and call structure */
#pragma push
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
s32 rand(void);
#include "wb/lib_r4f.h"

/* Puts a node definition at the end of the child list of self and sets its parent. */
void BpcDef_AppendChild(BpcNodeDef *self, BpcNodeDef *child) {
    BpcNodeDef *last;

    child->parent = self;
    last = self->child;
    if (last != NULL) {
        while (last->next != NULL) {
            last = last->next;
        }
        last->next = child;
    } else {
        self->child = child;
    }
}
#pragma pop

/* 801BD638 size 0x5C8 likely: position, rotation, scale */
#pragma push
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4f.h"
void *memcpy(void *dst, const void *src, u32 size);
void BpcMtx44_Identity(BpcMtx44 mtx);
void PSMTXConcat(BpcMtx34 a, BpcMtx34 b, BpcMtx34 out);
void PSMTXScale(BpcMtx34 mtx, f32 x, f32 y, f32 z);
void PSMTXRotRad(BpcMtx34 mtx, char axis, f32 angle);
void PSMTXTrans(BpcMtx34 mtx, f32 x, f32 y, f32 z);
void PSVECScale(const BpcVec3 *src, BpcVec3 *dst, f32 scale);
void PSVECAdd(const BpcVec3 *a, const BpcVec3 *b, BpcVec3 *out);
void BpcVec3Curve_Update(BpcTrack *self, s32 ticks);
void BpcInstance_UpdateTransformCurves(BpcNode *self, s32 ticks);

#define DEGREES(x) (0.017453292f * (x))

static inline s32 BpcNode_Age(BpcNode *self, s32 ticks) {
    const BpcNodeDef *def = self->def;

    self->age += ticks;
    if ((def->flags & BPC_DEF_LIFE) && self->life - self->age < 0) {
        self->flags |= BPC_FINISHED;
        return 0;
    }
    return 1;
}

/* scale, then rotation around z, x, y, then translation */
static inline s32 BpcNode_ApplyTransform(BpcNode *self, s32 ticks) {
    BpcMtx44 local;
    BpcMtx44 rotation;

    BpcInstance_UpdateTransformCurves(self, ticks);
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
    PSMTXConcat(self->worldMtx, local, self->worldMtx);
    self->worldMtx[0][3] += self->fall.x;
    self->worldMtx[1][3] += self->fall.y;
    self->worldMtx[2][3] += self->fall.z;
    return 1;
}

static inline void BpcNode_InheritScale(BpcNode *self, BpcNode *parent) {
    if (parent->def->flags & BPC_DEF_UNIFORM_SCALE) {
        self->parentScale.x *= parent->parentScale.x * parent->scale.value.x;
        self->parentScale.y *= parent->parentScale.y * parent->scale.value.x;
        self->parentScale.z *= parent->parentScale.z * parent->scale.value.x;
    } else {
        self->parentScale.x *= parent->parentScale.x * parent->scale.value.x;
        self->parentScale.y *= parent->parentScale.y * parent->scale.value.y;
        self->parentScale.z *= parent->parentScale.z * parent->scale.value.z;
    }
}

static inline void BpcNode_InheritStartScale(BpcNode *self, BpcNode *parent) {
    const BpcNodeDef *def = parent->def;

    if (def->flags & BPC_DEF_UNIFORM_SCALE) {
        self->parentScale.x *= parent->parentScale.x * def->scale.value.x;
        self->parentScale.y *= parent->parentScale.y * def->scale.value.x;
        self->parentScale.z *= parent->parentScale.z * def->scale.value.x;
    } else {
        self->parentScale.x *= parent->parentScale.x * def->scale.value.x;
        self->parentScale.y *= parent->parentScale.y * def->scale.value.y;
        self->parentScale.z *= parent->parentScale.z * def->scale.value.z;
    }
}

#define FLOOR_ZERO(x) (0.0f > (x) ? 0.0f : (x))

/* Advances the position, rotation, scale and fall of a node by the given ticks. Before that it builds the world
 * matrix from the parent; the definition flags say which parts follow the parent now and which stay as they
 * were at the birth of the node. */
void BpcInstance_UpdateTransformCurves(BpcNode *self, s32 ticks) {
    BpcVec3 step;
    s32 inherit;
    u32 uniform;
    const BpcNodeDef *def = self->def;
    BpcNode *parent = self->parent;

    if (parent != NULL) {
        inherit = def->flags & BPC_DEF_INHERIT_MASK;
        /* start with no scale of the parent and an identity matrix */
        self->parentScale.x = 1.0f;
        self->parentScale.y = 1.0f;
        self->parentScale.z = 1.0f;
        BpcMtx44_Identity(self->worldMtx);
        switch (inherit) {
        /* the place of birth, no rotation */
        case 0:
            self->worldMtx[0][3] = self->birthMtx[0][3];
            self->worldMtx[1][3] = self->birthMtx[1][3];
            self->worldMtx[2][3] = self->birthMtx[2][3];
            self->worldMtx[3][3] = self->birthMtx[3][3];
            break;
        /* the present place of the parent, no rotation */
        case BPC_DEF_FOLLOW_TRANSLATION:
            self->worldMtx[0][3] = parent->worldMtx[0][3];
            self->worldMtx[1][3] = parent->worldMtx[1][3];
            self->worldMtx[2][3] = parent->worldMtx[2][3];
            self->worldMtx[3][3] = parent->worldMtx[3][3];
            break;
        /* the present rotation of the parent, but the place of birth */
        case BPC_DEF_FOLLOW_PARENT:
            self->worldMtx[0][0] = parent->worldMtx[0][0];
            self->worldMtx[0][1] = parent->worldMtx[0][1];
            self->worldMtx[0][2] = parent->worldMtx[0][2];
            self->worldMtx[0][3] = parent->worldMtx[0][3];
            self->worldMtx[1][0] = parent->worldMtx[1][0];
            self->worldMtx[1][1] = parent->worldMtx[1][1];
            self->worldMtx[1][2] = parent->worldMtx[1][2];
            self->worldMtx[1][3] = parent->worldMtx[1][3];
            self->worldMtx[2][0] = parent->worldMtx[2][0];
            self->worldMtx[2][1] = parent->worldMtx[2][1];
            self->worldMtx[2][2] = parent->worldMtx[2][2];
            self->worldMtx[2][3] = parent->worldMtx[2][3];
            self->worldMtx[0][3] = self->birthMtx[0][3];
            self->worldMtx[1][3] = self->birthMtx[1][3];
            self->worldMtx[2][3] = self->birthMtx[2][3];
            self->worldMtx[3][3] = self->birthMtx[3][3];
            BpcNode_InheritScale(self, parent);
            break;
        /* place and rotation at birth */
        case BPC_DEF_BIRTH_ROTATION:
            memcpy(self->worldMtx, self->birthMtx, sizeof(BpcMtx44));
            BpcNode_InheritStartScale(self, parent);
            break;
        /* place and rotation of the parent as they are now */
        case BPC_DEF_FOLLOW_TRANSLATION | BPC_DEF_FOLLOW_PARENT:
            memcpy(self->worldMtx, parent->worldMtx, sizeof(BpcMtx44));
            BpcNode_InheritScale(self, parent);
            break;
        /* rotation at birth, but the present place of the parent */
        case BPC_DEF_BIRTH_ROTATION | BPC_DEF_FOLLOW_TRANSLATION:
            self->worldMtx[0][0] = self->birthMtx[0][0];
            self->worldMtx[0][1] = self->birthMtx[0][1];
            self->worldMtx[0][2] = self->birthMtx[0][2];
            self->worldMtx[0][3] = self->birthMtx[0][3];
            self->worldMtx[1][0] = self->birthMtx[1][0];
            self->worldMtx[1][1] = self->birthMtx[1][1];
            self->worldMtx[1][2] = self->birthMtx[1][2];
            self->worldMtx[1][3] = self->birthMtx[1][3];
            self->worldMtx[2][0] = self->birthMtx[2][0];
            self->worldMtx[2][1] = self->birthMtx[2][1];
            self->worldMtx[2][2] = self->birthMtx[2][2];
            self->worldMtx[2][3] = self->birthMtx[2][3];
            self->worldMtx[0][3] = parent->worldMtx[0][3];
            self->worldMtx[1][3] = parent->worldMtx[1][3];
            self->worldMtx[2][3] = parent->worldMtx[2][3];
            self->worldMtx[3][3] = parent->worldMtx[3][3];
            BpcNode_InheritStartScale(self, parent);
            break;
        }
    }
    /* now the own movement */
    BpcVec3Curve_Update(&self->position, ticks);
    BpcVec3Curve_Update(&self->rotation, ticks);
    uniform = (def->flags & BPC_DEF_UNIFORM_SCALE) != 0;
    BpcVec3Curve_Update(&self->scale, ticks);
    /* the scale never goes below 0; with a uniform scale x is used for all three */
    self->scale.value.x = FLOOR_ZERO(self->scale.value.x);
    self->scale.value.y = uniform ? self->scale.value.x : FLOOR_ZERO(self->scale.value.y);
    self->scale.value.z = uniform ? self->scale.value.x : FLOOR_ZERO(self->scale.value.z);
    /* gravity makes the node fall faster and faster; 0.005 turns ticks into time units (200 ticks) */
    if (def->flags & BPC_DEF_GRAVITY) {
        PSVECScale((const BpcVec3 *) &def->gravity, &step, 0.005f * (u32) ticks);
        PSVECAdd(&self->fallSpeed, &step, &self->fallSpeed);
        PSVECScale(&self->fallSpeed, &step, 0.005f * (u32) ticks);
        PSVECAdd(&self->fall, &step, &self->fall);
    }
}
#pragma pop
