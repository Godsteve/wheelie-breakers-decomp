/* lib/libs/middleware_particle_bpc_effect.c  0x801C2218-0x801C2300. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

void BpcEffect_Delete(s32 arg0);
void BpcGroup_DestroyChildren(void *arg0);
void BpcGroup_FreeEmitters(void *arg0);
void BpcInstance_Free(BpcInstance *self);

/* 801C2218 size 0xAC likely: builds root instance */
#pragma push
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4f.h"

s32 BpcInstance_Alloc(BpcNode **out);
void BpcMtx44_Identity(BpcMtx44 mtx);
s32 BpcGroup_Init(BpcNode *self, BpcNode *parent, const BpcNodeDef *def);

static inline s32 BpcEffect_Attach(BpcNode *self, BpcNode **out) {
    *out = self;
    (*out)->type = BPC_NODE_GROUP;
    return BPC_OK;
}

static inline s32 BpcEffect_Init(BpcNode *self, const BpcNodeDef *def) {
    self->flags = 0;
    self->type = BPC_NODE_GROUP;
    self->u.group.drawCount = 0;
    self->u.group.drawScale.x = 1.0f;
    self->u.group.drawScale.y = 1.0f;
    self->u.group.drawScale.z = 1.0f;
    self->u.group.drawScale.w = 1.0f;
    BpcMtx44_Identity(self->birthMtx);
    BpcMtx44_Identity(self->worldMtx);
    return BpcGroup_Init(self, NULL, def);
}

/* Starts an effect: takes a running node, hands it out and prepares it from the definition. out receives the
 * effect. Returns BPC_OK or an error. When the attach step fails, the good result of the allocation is
 * returned. */
s32 BpcEffect_Start(const BpcNodeDef *def, BpcNode **out) {
    BpcNode *effect = NULL;
    s32 result = BpcInstance_Alloc(&effect);

    if (result != BPC_OK || BpcEffect_Attach(effect, out) != BPC_OK) {
        return result;
    }
    return BpcEffect_Init(effect, def);
}
#pragma pop

/* 801C22C4 size 0x3C likely: position in the library object order, behaviour and call structure */
void BpcEffect_Delete(s32 arg0) {
    BpcGroup_FreeEmitters((void *) arg0);
    BpcGroup_DestroyChildren((void *) arg0);
    BpcInstance_Free((BpcInstance *) arg0);
}
