/* game/race1/race_race_monster__8006E698.c: RaceMonster_StartAttack. Belongs to game/race1/race_race_monster.c, kept apart because its declarations differ from its neighbours'. */
/* 8006E698 size 0x15C tested: idle to attack, returns 1, takes a new serial | live: off: no attack */
#include "wb/race1.h"

s32 RaceManager_NextSerial(RaceManager *self);
/* one detail level seen from the start of RaceMonster; the next level is 0x10 bytes further */
typedef struct MonsterDetailView {
    u8 unk0[0x4C];
    /* 0x4C */ void *bodyMotion[4];
    u8 unk5C[0x20];
    /* 0x7C */ void *cardMotion[4];
} MonsterDetailView;

void *MonsterInfo_FindAction(void *info, s16 cardId, s32 kind);
void MonsterAction_SetCenter(void *action, RaceVec3 center, f32 radius);

/* Starts the attack of the monster: attack action and attack animation. Only possible from the idle state (3);
 * returns 1 when the attack was started. */
s32 RaceMonster_StartAttack(RaceMonster *self) {
    s32 i;
    MonsterDetailView *detail;

    if (self->state == 0) {
        return 0;
    }
    if (self->state != 3) {
        return 0;
    }
    /* Remove the synchro summon flag. */
    self->flags &= ~0x10;
    self->state = 4;
    /* Action kind 2 is the attack. */
    MonsterAction_SetAction(self->action, MonsterInfo_FindAction(((RaceResource *)self->res)->monsterInfo, self->cardId, 2));
    MonsterAction_SetCenter(self->action, self->center, self->radius);
    MonsterAction_Start(self->action);
    /* Blend 5 frames from the old animation; none if there was no old one. */
    self->blendFrames = 5;
    if (self->anim < 0) {
        self->blendFrames = 0;
    }
    self->prevAnim = self->anim;
    self->anim = 2;
    if (self->modelGroup[0] != NULL) {
        /* Start the animation of body and effect model (cardModel) for both detail levels; the view moves on by 0x10 bytes (4 pointers) each time. */
        for (i = 0, detail = (MonsterDetailView *)self; i < 2; i++, detail = (MonsterDetailView *)((u8 *)detail + 0x10)) {
            Motion_Restart(detail->bodyMotion[self->anim]);
            if (detail->cardMotion[self->anim] != NULL) {
                Motion_Restart(detail->cardMotion[self->anim]);
            }
        }
        RaceMonster_UpdateAnimBlend(self);
    }
    /* Every attack gets its own number. */
    self->attackSerial = RaceManager_NextSerial(self->race);
    return 1;
}
