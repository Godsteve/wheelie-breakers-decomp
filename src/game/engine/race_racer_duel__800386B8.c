/* game/engine/race_racer_duel__800386B8.c: RacerDuel_SummonFromHand. Belongs to game/engine/race_racer_duel.c, kept apart because its declarations differ from its neighbours'. */
/* 800386B8 size 0x14C proven: picks a monster card in hand by filter */
#include "wb/engine.h"

typedef struct CardRecord { u16 number; u16 kind; u16 index; } CardRecord;
typedef struct MonsterRecord { s16 unk0[2]; s16 kind; s16 unk6[4]; s16 monsterType; } MonsterRecord;
extern void *gCardInfo;
CardRecord *CardInfo_GetCard(void *info, s32 card);
MonsterRecord *CardInfo_GetMonster(void *info, s32 index);
s32 Random_Get(void);
void RaceMonster_SetNoSynchroFlag(void *monster);

/* filter: 0 any monster, -1 monster type 0 (Dragon), -6 kind 3 (Synchro) */
s32 RacerDuel_SummonFromHand(RacerDuel *self, s32 filter) {
    s16 slots[10];
    s32 slotCount = 0;
    s16 i;
    s32 result;

    for (i = 0; i < self->handCount; i++) {
        if (self->handState[i] == 0 || self->handState[i] == 7) {
            CardRecord *card = CardInfo_GetCard(gCardInfo, self->hand[i]);

            if (card != NULL && card->kind == 0) {
                MonsterRecord *monster = CardInfo_GetMonster(gCardInfo, card->index);

                switch (filter) {
                case 0:
                    slots[slotCount++] = i;
                    break;
                case -6:
                    if (monster->kind == 3) {
                        slots[slotCount++] = i;
                    }
                    break;
                case -1:
                    if (monster->monsterType == 0) {
                        slots[slotCount++] = i;
                    }
                    break;
                }
            }
        }
    }
    result = 0;
    if (slotCount > 0) {
        s32 pick = Random_Get() % slotCount;

        self->flags |= 0x10000;
        result = 1;
        self->busyCard = slots[pick];
        RaceMonster_SetNoSynchroFlag(self->monster);
    }
    return result;
}
