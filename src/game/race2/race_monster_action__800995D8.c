/* game/race2/race_monster_action__800995D8.c: MonsterAction_Start. Belongs to game/race2/race_monster_action.c, kept apart because its declarations differ from its neighbours'. */
/* 800995D8 size 0x178 proven: creates model, anims and effects of the action */
#include "wb/race2.h"

#pragma use_lmw_stmw off
/* MonsterActionRecord with the visual part filled in */
typedef struct ActionRecord {
    u8 unk0[0x4];
    s16 lastFrame; /* 0x4 */
    s16 hitFrame[10]; /* 0x6 */
    s16 cancelFrame; /* 0x1A */
    u8 unk1C[0x84];
    s16 effectIndex[2]; /* 0xA0 -1 none */
    s16 effectStart[2]; /* 0xA4 */
    u8 unkA8[0x48];
    s16 modelIndex; /* 0xF0 -1 none */
    s16 unkF2; /* 0xF2 */
    s16 modelStart; /* 0xF4 */
    u8 unkF6[0x12];
    s16 fadeInStart; /* 0x108 -1 none */
    s16 fadeInFrames; /* 0x10A */
    s16 fadeOutStart; /* 0x10C -1 none */
    s16 fadeOutFrames; /* 0x10E */
    u32 flags; /* 0x110 */
} ActionRecord; /* size 0x114 */
void *operator_new(u32 size, s32 heap);
extern void *g_effectManager;
void *Effect_dtor(void *self, s16 flags);
void *Model_dtor(void *self, s32 flags);
AnmSet *AnmSet_dtor(AnmSet *self, s32 flags);
void *RaceResource_GetModelEffectFile(void *files, s32 index);
void *RaceResource_GetEffectHandle(void *files, s32 index);
void *EffectManager_CreateEffect(void *self, void *handle);
void *Model_ctorFile(void *self, void *file, s32 index);
void Model_ClearOutlineIds(void *self);
AnmSet *AnmSet_ctorIndex(AnmSet *self, void *file, void *model, s32 index, s32 loop);
void AnmSet_Restart(AnmSet *self);
void AnmSet_SetRate(AnmSet *self, f32 rate);

/* Starts the action from frame 0: creates its two effects and, if it has one, its own model with animations.
 * Old effects are deleted first; an old model only when the new action has a model too. */
void MonsterAction_Start(MonsterAction *self) {
    s32 i;
    s32 index;
    void *file;

    self->frame = 0;
    for (i = 0; i < 2; i++) {
        if (self->effect[i] != NULL) {
            Effect_dtor(self->effect[i], 1);
            self->effect[i] = NULL;
        }
        /* A negative number means the action has no such effect. */
        index = ((ActionRecord *) self->record)->effectIndex[i];
        if (index >= 0) {
            self->effect[i] = EffectManager_CreateEffect(g_effectManager, RaceResource_GetEffectHandle(self->files, index));
        }
    }
    /* The model of the action, also optional. */
    index = ((ActionRecord *) self->record)->modelIndex;
    if (index >= 0) {
        file = RaceResource_GetModelEffectFile(self->files, index);
        if (file != NULL) {
            void *model;
            AnmSet *anmSet;
            if (self->model != NULL) {
                Model_dtor(self->model, 1);
                self->model = NULL;
            }
            if (self->anmSet != NULL) {
                AnmSet_dtor(self->anmSet, 1);
                self->anmSet = NULL;
            }
            model = operator_new(0x34, 1);
            if (model != NULL) {
                model = Model_ctorFile(model, file, 0);
            }
            self->model = model;
            Model_ClearOutlineIds(self->model);
            anmSet = operator_new(sizeof(AnmSet), 1);
            if (anmSet != NULL) {
                anmSet = AnmSet_ctorIndex(anmSet, file, self->model, 0, 1);
            }
            self->anmSet = anmSet;
            AnmSet_Restart(self->anmSet);
            /* The animation stands still for now. */
            AnmSet_SetRate(self->anmSet, 0.0f);
        }
    }
    /* None of the 6 sounds is playing yet. */
    self->seHandle[0] = 0;
    self->seHandle[1] = 0;
    self->seHandle[2] = 0;
    self->seHandle[3] = 0;
    self->seHandle[4] = 0;
    self->seHandle[5] = 0;
}
