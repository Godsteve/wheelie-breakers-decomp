/* game/race1/race_race_monster__8006FD58.c: RaceMonster_StartDestroy. Belongs to game/race1/race_race_monster.c, kept apart because its declarations differ from its neighbours'. */
/* 8006FD58 size 0x180 tested: destroy effect and animation, state 6 | live: off: state stays 5 */
#include "wb/race1.h"

s32 MonsterInfo_FindAction(void *arg0, s32 arg1, s32 arg2);
/* one detail level seen from the start of RaceMonster; the next level is 0x10 bytes further */
typedef struct MonsterDetailView {
    u8 unk0[0x4C];
    /* 0x4C */ void *bodyMotion[4];
    u8 unk5C[0x20];
    /* 0x7C */ void *cardMotion[4];
} MonsterDetailView;

typedef struct RacerNo { u8 unk0[0x2C]; s32 racerNo; } RacerNo;
void MonsterAction_Start(void *self);

/* Starts the destruction of the monster: destroy action and animation, state 6, and the duel is told that the
 * monster is gone. Does nothing if this is already running; without a monster only the state is cleared. */
void RaceMonster_StartDestroy(RaceMonster *self) {
    RaceVec3 target;
    s32 i;
    MonsterDetailView *detail;

    if (self->cardId < 0) {
        self->state = 0;
        return;
    }
    if (self->state != 6) {
    MonsterAction_Stop(self->action);
    /* Action kind 3 is the destruction. */
    MonsterAction_SetAction(self->action, MonsterInfo_FindAction(self->monsterInfo, (s16)self->cardId, 3));
    target = self->center;
    MonsterAction_SetCenter(self->action, &target, self->radius);
    MonsterAction_Start(self->action);
    /* Blend 5 frames from the old animation; none if there was no old one. */
    self->blendFrames = 5;
    if (self->anim < 0) {
        self->blendFrames = 0;
    }
    self->prevAnim = self->anim;
    self->anim = 3;
    if (self->modelGroup[0] != NULL) {
        /* Start the animation of body and effect model (cardModel) for both detail levels. */
        for (i = 0, detail = (MonsterDetailView *)self; i < 2; i++, detail = (MonsterDetailView *)((u8 *)detail + 0x10)) {
            Motion_Restart(detail->bodyMotion[self->anim]);
            if (detail->cardMotion[self->anim] != NULL) {
                Motion_Restart(detail->cardMotion[self->anim]);
            }
        }
        RaceMonster_UpdateAnimBlend(self);
    }
    self->state = 6;
    /* Tell the duel and end every effect that came from this monster. */
    RacerDuel_OnMonsterDestroyed(self->duel);
    RacerDuel_RemoveEffectsById(self->duel, *(s32 *)self->unk198);
    RacerDuel_EndMonsterEffects(self->duel);
    /* Status bit 22 for the list of the race display = monster destroyed. */
    RaceManager_SetHudStatusFlag16C(self->race, ((RacerNo *)self->racer)->racerNo, 22);
    self->flags &= ~8;
    }
}
