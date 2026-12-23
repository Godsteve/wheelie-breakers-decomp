/* game/race1/race_race_monster_part5.c  0x8006E4C0-0x8006E698. File name and borders are suggestions; see docs/regions/race1.md. */
#include "wb/race1.h"

void RaceMonster_FadeOut(RaceMonster *self);
void RaceMonster_RequestDestroy(RaceMonster *self);
void RaceMonster_RequestRelease(RaceMonster *self);
void RaceMonster_SetNoSynchroFlag(RaceMonster *self);
void RaceMonster_StartDestroy(RaceMonster *self);

/* 8006E4C0 size 0x5C tested: state 7 fade, 30 frames, or later when summoning | live: off: monster stays after the return to the deck */
void RaceMonster_RequestRelease(RaceMonster *self) {
    s32 temp_r4;

    temp_r4 = self->state;
    if (temp_r4 != 0) {
        if ((temp_r4 == 2) || (((void *) self->prevAction != NULL) && ((s32) self->prevState == 2))) {
            self->nextState = 7;
            self->fadeTimer = 0x1E;
            return;
        }
        if (temp_r4 < 5) {
            self->state = 7;
            self->fadeTimer = 0x1E;
        }
    }
}

/* 8006E51C size 0x28 tested: destroys when idle, else sets flag 8 | live: The End of the Storm effect destroys the own monster through it */
void RaceMonster_RequestDestroy(RaceMonster *self) {
    s32 temp_r0;

    temp_r0 = self->state;
    if (temp_r0 == 3) {
        RaceMonster_StartDestroy(self);
        return;
    }
    if (temp_r0 != 0) {
        self->flags |= 8;
    }
}

/* 8006E544 size 0x10 tested: sets flag 0x20, which skips the synchro test on the next summon | live: Synchro Blast Wave over a tuner: flag stays 0; off: 0x10 */
void RaceMonster_SetNoSynchroFlag(RaceMonster *self) {
    self->flags |= 0x20;
}

/* 8006E554 size 0x11C likely: idle effect and animation, state 3 | live: not reached */
/* one detail level seen from the start of RaceMonster; the next level is 0x10 bytes further */
typedef struct MonsterDetailView {
    u8 unk0[0x4C];
    /* 0x4C */ void *bodyMotion[4];
    u8 unk5C[0x20];
    /* 0x7C */ void *cardMotion[4];
} MonsterDetailView;

void *MonsterInfo_FindAction(void *info, s16 cardId, s32 kind);
void MonsterAction_SetCenter(void *action, RaceVec3 center, f32 radius);

/* Lets the monster go into its idle state: idle action, idle animation on both detail levels. Does nothing when
 * no monster is there (state 0). */
void RaceMonster_StartIdle(RaceMonster *self) {
    s32 i;
    MonsterDetailView *detail;

    if (self->state != 0) {
        /* Action kind 4 is used while idle. */
        MonsterAction_SetAction(self->action, MonsterInfo_FindAction(self->monsterInfo, self->cardId, 4));
        MonsterAction_SetCenter(self->action, self->center, self->radius);
        MonsterAction_Start(self->action);
        self->state = 3;
        /* No animation before this one: do not blend. */
        if (self->anim < 0) {
            self->blendFrames = 0;
        }
        self->prevAnim = self->anim;
        self->anim = 1;
        if (self->modelGroup[0] != NULL) {
            /* The view moves on by 0x10 bytes (4 pointers) for each detail level. */
            for (i = 0, detail = (MonsterDetailView *)self; i < 2; i++, detail = (MonsterDetailView *)((u8 *)detail + 0x10)) {
                Motion_Restart(detail->bodyMotion[self->anim]);
                if (detail->cardMotion[self->anim] != NULL) {
                    Motion_Restart(detail->cardMotion[self->anim]);
                }
            }
            RaceMonster_UpdateAnimBlend(self);
        }
    }
}

/* 8006E670 size 0x28 likely: state 8, 30 frames | live: ran only where expected */
void RaceMonster_FadeOut(RaceMonster *self) {
    s32 temp_r0;

    temp_r0 = self->state;
    if ((temp_r0 != 0) && (temp_r0 < 5)) {
        self->state = 8;
        self->fadeTimer = 0x1E;
    }
}
