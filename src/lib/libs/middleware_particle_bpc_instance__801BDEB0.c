/* lib/libs/middleware_particle_bpc_instance__801BDEB0.c: BpcGroup_Init. Belongs to lib/libs/middleware_particle_bpc_instance.c, kept apart because its declarations differ from its neighbours'. */
/* 801BDEB0 size 0x204 likely: position in the library object order, behaviour and call structure */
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

s32 BpcEmitter_Create(const BpcNodeDef *def, BpcGenerator **out);

/* Prepares a running group: life time, matrix at birth, the start of all its animated values and one emitter
 * for each child of the definition. Returns BPC_OK, or BPC_ERR_MEMORY when no emitter is free. */
s32 BpcGroup_Init(BpcNode *self, BpcNode *parent, const BpcNodeDef *def) {
    const BpcNodeDef *child = def->child;
    BpcGenerator *generator;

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
    self->u.group.generators = NULL;
    /* make an emitter for each child and put it in front of the list */
    while (child != NULL) {
        if (BpcEmitter_Create(child, &generator) != BPC_OK) {
            return BPC_ERR_MEMORY;
        }
        self->u.group.generators = self->u.group.generators == NULL
                                       ? generator
                                       : (generator->next = self->u.group.generators, generator);
        child = child->next;
    }
    return BPC_OK;
}
