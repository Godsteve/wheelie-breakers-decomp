/* game/race1/race_race_monster_part2.c  0x8006CDD0-0x8006DA68. File name and borders are suggestions; see docs/regions/race1.md. */
#include "wb/race1.h"

void *AnmBlend_dtor(void *self, s32 mode);
void *AnmSet_dtor(void *self, s32 mode);
void *G3dResource_dtor(G3dResource *self, s32 mode);
void *ModelGroup_dtor(void *self, s32 mode);
void *Model_dtor(void *self, s32 mode);
void MonsterAction_CalcEffects(void *arg0, void *arg1, void *arg2, s32 arg3);
void MonsterAction_SetFiles(void *self, RaceResource *res);
void *MonsterAction_ctor(void *self);
void *MonsterAction_dtor(void *self, s32 mode);
void *Motion_dtor(void *self, s32 mode);
void Mtx34_dtor(f32 (*self)[4], s32 mode);
void RaceMonster_DestroyModels(RaceMonster *self);
void RaceMonster_Init(RaceMonster *self, RaceResource *res);
void RaceMonster_Reset(RaceMonster *self);
void RaceMonster_UpdateEffects(RaceMonster *self);
RaceMonster *RaceMonster_dtor(RaceMonster *self, s16 inCharge);
void __dl__FPv(void *block);
void *operator_new(u32 size, s32 heap);
void *operator_new_array(u32 size, s32 heap);

/* 8006CDD0 size 0x1F0 likely: deletes them | live: ran only where expected */
/* Destructor of the monster. Deletes models, motions, blends and actions of both detail levels; with inCharge
 * above 0 the object itself too. */
RaceMonster *RaceMonster_dtor(RaceMonster *self, s16 inCharge) {
    s32 i;
    s32 j;

    if (self != NULL) {
        /* The groups go first, before the models that are in them. */
        if (self->modelGroup[0] != NULL) {
            ModelGroup_dtor(self->modelGroup[0], 1);
            self->modelGroup[0] = NULL;
        }
        if (self->modelGroup[1] != NULL) {
            ModelGroup_dtor(self->modelGroup[1], 1);
            self->modelGroup[1] = NULL;
        }
        /* Parts of each detail level. */
        for (i = 0; i < 2; i++) {
            if (self->modelBuffer[i][0] != NULL) {
                __dl__FPv(self->modelBuffer[i][0]);
                self->modelBuffer[i][0] = NULL;
            }
            if (self->modelBuffer[i][1] != NULL) {
                __dl__FPv(self->modelBuffer[i][1]);
                self->modelBuffer[i][1] = NULL;
            }
            if (self->bodyModel[i] != NULL) {
                Model_dtor(self->bodyModel[i], 1);
                self->bodyModel[i] = NULL;
            }
            if (self->resource[i] != NULL) {
                G3dResource_dtor(self->resource[i], 1);
                self->resource[i] = NULL;
            }
            if (self->cardModel[i] != NULL) {
                Model_dtor(self->cardModel[i], 1);
                self->cardModel[i] = NULL;
            }
            /* The 4 animations of the body and the effect model (cardModel). */
            for (j = 0; j < 4; j++) {
                if (self->bodyMotion[i][j] != NULL) {
                    Motion_dtor(self->bodyMotion[i][j], 1);
                    self->bodyMotion[i][j] = NULL;
                }
                if (self->cardMotion[i][j] != NULL) {
                    Motion_dtor(self->cardMotion[i][j], 1);
                    self->cardMotion[i][j] = NULL;
                }
            }
            if (self->bodyBlend[i] != NULL) {
                AnmBlend_dtor(self->bodyBlend[i], 1);
                self->bodyBlend[i] = NULL;
            }
            if (self->cardBlend[i] != NULL) {
                AnmBlend_dtor(self->cardBlend[i], 1);
                self->cardBlend[i] = NULL;
            }
            if (self->anmSet[i] != NULL) {
                AnmSet_dtor(self->anmSet[i], 1);
                self->anmSet[i] = NULL;
            }
        }
        /* The two monster actions. */
        if (self->actionA != NULL) {
            MonsterAction_dtor(self->actionA, 1);
            self->actionA = NULL;
        }
        if (self->actionB != NULL) {
            MonsterAction_dtor(self->actionB, 1);
            self->actionB = NULL;
        }
        Mtx34_dtor(self->mtx, -1);
        if (inCharge > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}

/* 8006CFC0 size 0xD0 likely: allocates two model buffers per detail level, creates two effect objects | live: ran only where expected */
/* Sets up the monster object once: reserves model memory big enough for the largest monster and creates the two
 * action players. */
void RaceMonster_Init(RaceMonster *self, RaceResource *res) {
    s32 detail;
    void *action;

    self->res = res;
    /* Two buffers for each detail level. */
    for (detail = 0; detail < 2; detail++) {
        self->modelBufferSize[detail] = res->maxMonsterSize[detail] + 0x10;
        self->modelBuffer[detail][0] = operator_new_array(self->modelBufferSize[detail], 1);
        self->modelBuffer[detail][1] = operator_new_array(self->modelBufferSize[detail], 1);
    }
    /* 0x78 is the size of a MonsterAction. */
    action = operator_new(0x78, 1);
    if (action != NULL) {
        action = MonsterAction_ctor(action);
    }
    self->actionA = action;
    MonsterAction_SetFiles(self->actionA, res);
    action = operator_new(0x78, 1);
    if (action != NULL) {
        action = MonsterAction_ctor(action);
    }
    self->actionB = action;
    MonsterAction_SetFiles(self->actionB, res);
    self->monsterInfo = res->monsterInfo;
}

/* 8006D090 size 0x64 tested: no card, state 0 | live: restart, off: old monster stays in state 3; on: state 0 */
void RaceMonster_Reset(RaceMonster *self) {
    RaceMonster_DestroyModels(self);
    self->state = 0;
    self->card = NULL;
    self->cardId = -1;
    self->prevCardId = -1;
    self->flags = 0;
    M2C_FIELD(self, s32 *, 0x30) = 0;
    self->bufferNo = 0;
    self->unk1C4[0] = 0;
    self->unk1C4[1] = 0;
    self->action = NULL;
    self->prevAction = NULL;
    self->nextState = 0;
}

/* 8006D0F4 size 0x908 likely: state machine 0..8 (table 80268388): summon, idle, attack, destroy, fade | live: ran only where expected */
#pragma push
#pragma use_lmw_stmw off
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)

/* parts of Racer that are used here */
typedef struct RacerView {
    u8 unk0[0x2C];
    s32 racerNo; /* 0x2C */
    u8 unk30[0x530];
    u8 unk560; /* 0x560 1 in the tunnel, passed to the action */
} RacerView;

s32 MonsterAction_IsEnd(void *self);
void MonsterAction_Stop(void *self);
s32 MonsterAction_IsPastMotionStartFrame(void *self);
s32 MonsterAction_HasFlag2(void *self);
s32 MonsterAction_IsHitFrame(void *self);
s32 MonsterAction_GetAlpha(void *self);
void MonsterAction_SetAction(void *self, void *entry);
void MonsterAction_SetCenter(void *self, RaceVec3 center, f32 radius);
void MonsterAction_Start(void *self);
void MonsterAction_Update(void *self, RaceVec3 pos, s32 isInTunnel, s32 soundOn);
void *MonsterInfo_FindAction(void *info, s16 cardId, s32 kind);
void Motion_SetRate(void *self, f32 rate);
void Motion_Restart(void *self);
s32 Motion_IsFinished(void *self);
s32 ModelGroup_SetOutlineIds(void *self, s32 id);
void ModelGroup_ClearOutlineIds(void *self);
void ModelGroup_SetAlpha(void *self, u8 alpha);
void ModelGroup_ResetMaterials(void *self);
s32 RaceManager_IsSummonCameraEnabled(void *self);
void RaceManager_ResetCameraMode(void *self, s32 racerNo);
s32 Racer_IsAutoDrive(void *self);
void Racer_SetTemporaryAI(void *self, s32 on);
void RacerDuel_RemoveEffectsById(void *self, s32 effectId);
void RacerDuel_EndMonsterEffects(void *self);
void RacerDuel_CheckTraps(void *self, s32 trigger, s32 value, s32 racerNo);
void RacerDuel_MonsterAttack(void *self, s32 attackSerial);
void RaceMonster_UpdateMatrix(RaceMonster *self, s32 restart);
void RaceMonster_UpdateAnimBlend(RaceMonster *self);
void RaceMonster_OnSummoned(RaceMonster *self);
void RaceMonster_DestroyModels(RaceMonster *self);
void RaceMonster_CreateModels(RaceMonster *self);
void RaceMonster_StartDestroy(RaceMonster *self);
s32 RaceMonster_ApplyCardEffects(RaceMonster *self, s32 trigger, s32 value, s32 racerNo);

/* the camera and the controls go back to the player after the summon scene */
static inline void EndSummonCamera(RaceMonster *self) {
    if (RaceManager_IsSummonCameraEnabled(self->race)) {
        s32 racerNo = ((RacerView *)self->racer)->racerNo;

        if (!Racer_IsAutoDrive(self->racer)) {
            RaceManager_ResetCameraMode(self->race, racerNo);
        }
        Racer_SetTemporaryAI(self->racer, 0);
    }
}

static inline void StartIdleAction(RaceMonster *self) {

    MonsterAction_SetAction(self->action, MonsterInfo_FindAction(self->monsterInfo, self->cardId, 4));
    MonsterAction_SetCenter(self->action, self->center, self->radius);
    MonsterAction_Start(self->action);
}

static inline void StartAnim(RaceMonster *self, s32 anim) {
    s32 i;

    if (self->anim < 0) {
        self->blendFrames = 0;
    }
    self->prevAnim = self->anim;
    self->anim = anim;
    if (self->modelGroup[0] != NULL) {
        for (i = 0; i < 2; i++) {
            Motion_Restart(self->bodyMotion[i][self->anim]);
            if (self->cardMotion[i][self->anim] != NULL) {
                Motion_Restart(self->cardMotion[i][self->anim]);
            }
        }
        RaceMonster_UpdateAnimBlend(self);
    }
}

static inline void EndEffects(RaceMonster *self) {
    RacerDuel_RemoveEffectsById(self->duel, *(s32 *)self->unk198);
    RacerDuel_EndMonsterEffects(self->duel);
}

static inline void ClearCard(RaceMonster *self) {
    self->cardId = -1;
    self->card = NULL;
    self->state = 0;
}

static inline void SetAlpha(RaceMonster *self, s32 alpha) {
    ModelGroup_SetAlpha(self->modelGroup[0], alpha);
    ModelGroup_ClearOutlineIds(self->modelGroup[0]);
    if (self->modelGroup[1] != NULL) {
        ModelGroup_SetAlpha(self->modelGroup[1], alpha);
    }
}

static inline u8 Racer_GetUnk560(void *racer) {
    return ((RacerView *)racer)->unk560;
}

static inline void UpdateAction(RaceMonster *self, void **action, u8 value) {
    MonsterAction_Update(*action, self->pos, value, self->isMainView);
}

/* one frame of the monster of a racer: actions, animations, state and transparency */
void RaceMonster_Update(RaceMonster *self, u8 isMainView) {
    s32 i;
    s32 fade;
    s32 fade2;
    u8 value;
    s32 alpha;

    self->isMainView = isMainView;
    if (self->state != 0) {
        RaceMonster_UpdateMatrix(self, 0);
        if (self->blendFrames > 0) {
            self->blendFrames--;
            RaceMonster_UpdateAnimBlend(self);
        }
        if (self->prevAction != NULL && MonsterAction_IsEnd(self->prevAction)) {
            MonsterAction_Stop(self->prevAction);
            self->prevAction = NULL;
            switch (self->prevState) {
                case 2:
                    RaceMonster_OnSummoned(self);
                    EndSummonCamera(self);
                    if (self->nextState != 0 && self->state < 5) {
                        self->state = self->nextState;
                        self->nextState = 0;
                    }
                    break;
            }
        }
        if (self->action != NULL && MonsterAction_IsPastMotionStartFrame(self->action)) {
            for (i = 0; i < 2; i++) {
                if (self->bodyModel[i] != NULL) {
                    Motion_SetRate(self->bodyMotion[i][self->anim], 1.0f);
                    if (self->cardModel[i] != NULL) {
                        Motion_SetRate(self->cardMotion[i][self->anim], 1.0f);
                    }
                }
            }
        }
        if (self->unk1C4[0]) {
            if (self->modelGroup[0] != NULL) {
                ModelGroup_SetOutlineIds(self->modelGroup[0], 0);
            }
            self->unk1C4[0] = 0;
        }
        switch (self->state) {
            case 0:
                break;
            case 1:
                if (self->nextState != 0) {
                    self->state = self->nextState;
                    self->nextState = 0;
                } else {
                    EndEffects(self);
                    RaceMonster_DestroyModels(self);
                    RaceMonster_CreateModels(self);
                }
                break;
            case 2:
                if (MonsterAction_IsEnd(self->action)) {
                    RaceMonster_OnSummoned(self);
                    MonsterAction_Stop(self->action);
                    StartIdleAction(self);
                    self->state = 3;
                    StartAnim(self, 1);
                    EndSummonCamera(self);
                    if (self->nextState != 0) {
                        self->state = self->nextState;
                        self->nextState = 0;
                    }
                }
                break;
            case 5:
                RaceMonster_StartDestroy(self);
                break;
            case 6:
                if (MonsterAction_IsEnd(self->action)) {
                    s16 racerNo;

                    MonsterAction_Stop(self->action);
                    racerNo = ((RacerView *)self->racer)->racerNo;
                    RacerDuel_CheckTraps(self->duel, 9, 0, racerNo);
                    RaceMonster_ApplyCardEffects(self, 9, 0, racerNo);
                    RaceMonster_DestroyModels(self);
                    ClearCard(self);
                }
                break;
            case 3:
                break;
            case 4:
                if (MonsterAction_IsEnd(self->action)) {
                    MonsterAction_Stop(self->action);
                    self->state = 3;
                    if (self->prevAction == NULL) {
                        StartIdleAction(self);
                        StartAnim(self, 1);
                    }
                } else if (MonsterAction_IsHitFrame(self->action)) {
                    RacerDuel_MonsterAttack(self->duel, self->attackSerial);
                }
                break;
            case 7:
                if (--self->fadeTimer < 0) {
                    EndEffects(self);
                    RaceMonster_DestroyModels(self);
                    MonsterAction_Stop(self->action);
                    ClearCard(self);
                } else {
                    fade = 255.0f * (self->fadeTimer / 30.0f);
                    SetAlpha(self, fade);
                }
                break;
            case 8:
                if (--self->fadeTimer < 0) {
                    EndEffects(self);
                    RaceMonster_DestroyModels(self);
                    MonsterAction_Stop(self->action);
                    ClearCard(self);
                } else {
                    fade2 = 255.0f * (self->fadeTimer / 30.0f);
                    SetAlpha(self, fade2);
                }
                break;
        }
        if (self->bodyMotion[0][self->anim] != NULL && Motion_IsFinished(self->bodyMotion[0][self->anim]) && self->action != NULL && MonsterAction_HasFlag2(self->action) && self->state < 5 && self->state > 0) {
            self->prevAction = self->action;
            if (self->action == self->actionA) {
                self->action = self->actionB;
            } else {
                self->action = self->actionA;
            }
            self->prevState = self->state;
            StartIdleAction(self);
            self->blendFrames = 5;
            StartAnim(self, 1);
            self->state = 3;
        }
        value = Racer_GetUnk560(self->racer);
        if (self->prevAction != NULL) {
            UpdateAction(self, &self->prevAction, value);
        }
        self->flags &= ~0x40;
        if (self->action != NULL) {
            UpdateAction(self, &self->action, value);
            if (self->modelGroup[0] != NULL) {
                alpha = MonsterAction_GetAlpha(self->action);
                if ((u8)alpha == 0xFF) {
                    if (self->alpha != 0xFF) {
                        ModelGroup_ResetMaterials(self->modelGroup[0]);
                        if (self->modelGroup[1] != NULL) {
                            ModelGroup_ResetMaterials(self->modelGroup[1]);
                        }
                        self->unk1C4[1] = 1;
                    }
                } else {
                    SetAlpha(self, alpha);
                    self->flags |= 0x40;
                }
                self->alpha = alpha;
            }
        }
        if ((self->flags & 8) && self->state == 3 && (self->prevAction == NULL || self->prevState != 2)) {
            RaceMonster_StartDestroy(self);
        }
    }
}
#pragma pop

/* 8006D9FC size 0x6C tested: gives matrix and model to both effect objects | live: off: attack rays missing */
void RaceMonster_UpdateEffects(RaceMonster *self) {
    void *temp_r3;
    void *temp_r3_2;

    if ((s32) self->state != 0) {
        temp_r3 = self->prevAction;
        if (temp_r3 != NULL) {
            MonsterAction_CalcEffects(temp_r3, self->mtx[0], self->bodyModel[0], (s32) self->unkAC);
        }
        temp_r3_2 = self->action;
        if (temp_r3_2 != NULL) {
            MonsterAction_CalcEffects(temp_r3_2, self->mtx[0], self->bodyModel[0], (s32) self->unkAC);
        }
    }
}
