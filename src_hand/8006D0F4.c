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
