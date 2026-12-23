/* lib/libs/middleware_particle_bpc_instance__801BDC00.c: BpcGroup_Create. Belongs to lib/libs/middleware_particle_bpc_instance.c, kept apart because its declarations differ from its neighbours'. */
/* 801BDC00 size 0x214 likely: entry 0 of table 803B5E20 */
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
s32 BpcInstance_Alloc(BpcNode **out);

static inline s32 BpcGroup_InitInline(BpcNode *self, BpcNode *parent, const BpcNodeDef *def) {
    const BpcNodeDef *child = def->child;
    BpcGenerator *generator;

    self->flags &= ~(BPC_FINISHED | BPC_STOP_EMISSION);
    self->def = def;
    self->age = 0;
    self->life = def->flags & BPC_DEF_PARENT_LIFE ? parent->life : BPC_RANDOM_TICKS(def->life, def->lifeRange);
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
    BpcVec3Curve_Init(&self->position, &def->position);
    BpcVec3Curve_Init(&self->rotation, &def->rotation);
    BpcVec3Curve_Init(&self->scale, &def->scale);
    self->position.life = self->life;
    self->rotation.life = self->life;
    self->scale.life = self->life;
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

/* Creates a running group from its definition. parent may be NULL. The new node is returned through out; the
 * result is BPC_OK or the error of the allocation. An error inside the set-up is not passed on. */
s32 BpcGroup_Create(const BpcNodeDef *def, BpcNode *parent, BpcNode **out) {
    s32 result = BpcInstance_Alloc(out);

    if (result == BPC_OK) {
        (*out)->type = BPC_NODE_GROUP;
        BpcGroup_InitInline(*out, parent, def);
    }
    return result;
}
