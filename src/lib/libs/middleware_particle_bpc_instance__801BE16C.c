/* lib/libs/middleware_particle_bpc_instance__801BE16C.c: BpcGroup_Update. Belongs to lib/libs/middleware_particle_bpc_instance.c, kept apart because its declarations differ from its neighbours'. */
/* 801BE16C size 0x304 likely: entry 0 of table 803B5E40 */
#include "wb/libs.h"

#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4f.h"
void BpcMtx44_Identity(BpcMtx44 mtx);
void PSMTXConcat(BpcMtx34 a, BpcMtx34 b, BpcMtx34 out);
void PSMTXScale(BpcMtx34 mtx, f32 x, f32 y, f32 z);
void PSMTXRotRad(BpcMtx34 mtx, char axis, f32 angle);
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

extern s32 (*const sBpcCreateTable[2])(const BpcNodeDef *def, BpcNode *parent, BpcNode **out);
extern void (*const sBpcUpdateTable[2])(BpcNode *effect, BpcNode *self, s32 ticks);
extern void (*const lbl_803B5E48[2])(BpcNode *self); /* destroy functions */
s32 BpcEmitter_Count(BpcGenerator *self, s32 ticks);
BpcGenerator *BpcEmitter_Unlink(BpcGenerator *list, BpcGenerator *self);
void BpcEmitter_Free(BpcGenerator *self);

static inline void UpdateEmitters(BpcNode *self, BpcGenerator **list, s32 ticks) {
    u32 count;
    u32 type;
    BpcGenerator *nextGenerator;
    BpcGenerator *emitter;
    BpcNode *created;
    u32 i;

    emitter = *list;
    while (emitter != NULL) {
        type = emitter->def->type;
        count = BpcEmitter_Count(emitter, ticks);
        for (i = 0; i < count; i++) {
            sBpcCreateTable[type](emitter->def, self, &created);
        }
        if (emitter->flags & BPC_FINISHED) {
            nextGenerator = emitter->next;
            *list = BpcEmitter_Unlink(*list, emitter);
            BpcEmitter_Free(emitter);
            emitter = nextGenerator;
        } else {
            emitter = emitter->next;
        }
    }
}

/* Advances a running group: its age and transform, its emitters, and then all its children. Children that have
 * finished are removed. The group itself is finished when no child and no emitter is left. effect is the whole
 * effect, self the group. */
void BpcGroup_Update(BpcNode *effect, BpcNode *self, s32 ticks) {
    BpcGenerator **list;
    BpcNode *child;
    BpcGenerator *generator;
    u32 childType;
    BpcNode *node;

    /* stop here when the life time is over */
    if (!BpcNode_Age(self, ticks) || !BpcNode_ApplyTransform(self, ticks)) {
        return;
    }
    /* the effect shall end: remove all emitters, so that only the living children go on */
    if (effect->flags & BPC_STOP_EMISSION) {
        list = &self->u.group.generators;
        generator = *list;
        while (generator != NULL) {
            *list = BpcEmitter_Unlink(generator, generator);
            BpcEmitter_Free(generator);
            generator = *list;
        }
    } else {
        list = &self->u.group.generators;
        UpdateEmitters(self, list, ticks);
    }
    child = self->child;
    while (child != NULL) {
        /* update each child; a finished one is taken out of the list */
        childType = child->type;
        sBpcUpdateTable[childType](effect, child, ticks);
        if (child->flags & BPC_FINISHED) {
            node = child->next;
            lbl_803B5E48[childType](child);
            child = node;
        } else {
            child = child->next;
        }
    }
    /* nothing left to do */
    if (self->child == NULL && *list == NULL) {
        self->flags |= BPC_FINISHED;
    }
}
