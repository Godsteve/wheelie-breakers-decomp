#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
typedef struct RaceHud { u8 unk0[0x14]; void *lifeHuds[4]; } RaceHud;
typedef struct DuelTimersView { u8 unk0[0x24]; void *shots[2]; u8 unk2C[0x41C]; s32 timer448; u8 unk44C[0x40]; s32 frameCount; } DuelTimersView;
void RacerDuel_UseHandCard(RacerDuel *self, s32 slot, s32 force);
void RacerDuel_UpdateHand(RacerDuel *self);
void RacerDuel_UpdateSetCards(RacerDuel *self);
void RacerDuel_UpdateCardHud(RacerDuel *self, RaceHud *raceHud);
void RacerDuel_UpdatePlayable(RacerDuel *self);
s32 RaceMonster_IsIdle(void *monster);
s32 RaceMonster_GetCardAttackCost(void *monster);
void RacerDuel_UpdateHandHud(RacerDuel *self, RaceHud *raceHud);
void RacerDuel_UpdateMeters(RacerDuel *self, RaceHud *raceHud);
void RacerDuel_UpdateMessageHud(RacerDuel *self, RaceHud *raceHud);
void RaceLifeHud_StartChange(void *hud, s32 life, s32 oldLife);
void RacerDuel_UpdateLogHud(RacerDuel *self, RaceHud *raceHud);
void RacerDuel_UpdateCutIn(RacerDuel *self, RaceHud *raceHud);
s32 Effect_IsFinished(Effect *effect);
void *Effect_dtor(Effect *effect, s16 inCharge);
void Effect_Update(Effect *effect);
void RacerDuel_UpdateActivationHud(RacerDuel *self, RaceHud *raceHud);
void RacerDuel_UpdateStatusBits(RacerDuel *self);
void RacerDuel_RemoveEffect(RacerDuel *self, s32 slot);
void RacerDuel_UpdateEffectModelMtx(RacerDuel *self);
s32 Shot_IsFree(void *shot);
void RacerDuel_SendStatusToHud(RacerDuel *self);

static inline void RacerDuel_UpdateEffectTimes(RacerDuel *self) {
    s32 i;
    for (i = 0; i < 20; i++) {
        if (self->effects[i].type != 0 && self->effects[i].time > 0) {
            if (--self->effects[i].time == 0) {
                RacerDuel_RemoveEffect(self, i);
            }
        }
    }
}

/* Runs the card game of one racer for one frame: hand, set traps, running effects and, for human players, the
 * display. */
void RacerDuel_Update(RacerDuel *self, RaceHud *raceHud) {
    DuelTimersView *timers = (DuelTimersView *)self;
    s32 shot;

    /* busyCard is a hand place that was chosen earlier; use this card now. */
    if (self->busyCard >= 0) {
        RacerDuel_UseHandCard(self, self->busyCard, 1);
        self->busyCard = -1;
    }
    RacerDuel_UpdateHand(self);
    RacerDuel_UpdateSetCards(self);
    if (self->hudEnabled) {
        RacerDuel_UpdateCardHud(self, raceHud);
    }
    RacerDuel_UpdatePlayable(self);
    /* Flag 4 = attacking is not possible now. The cost must be covered by the counters, unless flag 0x80000 (free attack) is set. */
    self->flags &= ~4;
    if (self->fieldMonster >= 0) {
        if (RaceMonster_IsIdle(self->monster)) {
            s32 cost = RaceMonster_GetCardAttackCost(self->monster) - self->costModifierB;

            if (self->dCounter < cost && !(self->flags & 0x80000)) {
                self->flags |= 4;
            }
        } else {
            self->flags |= 4;
        }
    } else {
        self->flags |= 4;
    }
    /* Flag 0x800000 = the monster may not attack. */
    if (self->flags & 0x800000) {
        self->flags |= 4;
    }
    if (self->hudEnabled) {
        RacerDuel_UpdateHandHud(self, raceHud);
        RacerDuel_UpdateMeters(self, raceHud);
        RacerDuel_UpdateMessageHud(self, raceHud);
        /* Let the life point display move to the new value. */
        if (self->prevLifePoints != self->lifePoints || self->lifeChanged) {
            RaceLifeHud_StartChange(raceHud->lifeHuds[self->racer->index], self->lifePoints, self->prevLifePoints);
            self->lifeChanged = 0;
        }
        self->prevLifePoints = self->lifePoints;
        RacerDuel_UpdateLogHud(self, raceHud);
        RacerDuel_UpdateCutIn(self, raceHud);
        if (self->effect != NULL) {
            /* Delete the 2D effect when it has ended. */
            if (Effect_IsFinished(self->effect)) {
                if (self->effect != NULL) {
                    Effect_dtor(self->effect, 1);
                    self->effect = NULL;
                }
            } else {
                Effect_Update(self->effect);
            }
        }
    }
    RacerDuel_UpdateActivationHud(self, raceHud);
    RacerDuel_UpdateStatusBits(self);
    RacerDuel_UpdateEffectTimes(self);
    RacerDuel_UpdateEffectModelMtx(self);
    /* Forget shots that have ended and move the second one up to the first place. */
    for (shot = 0; shot < 2; shot++) {
        if (timers->shots[shot] != NULL && Shot_IsFree(timers->shots[shot])) {
            timers->shots[shot] = NULL;
            if (shot == 0 && timers->shots[1] != NULL) {
                timers->shots[0] = timers->shots[1];
                timers->shots[1] = NULL;
                shot = -1;
            }
        }
    }
    RacerDuel_SendStatusToHud(self);
    /* These timers count only when they were started; -1 = off. */
    if (timers->timer448 >= 0) {
        timers->timer448++;
    }
    if (self->timer278 >= 0) {
        self->timer278++;
    }
    timers->frameCount++;
}
