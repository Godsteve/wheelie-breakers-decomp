/* game/engine/race_racer_duel__800352B0.c: RacerDuel_CheckCondition. Belongs to game/engine/race_racer_duel.c, kept apart because its declarations differ from its neighbours'. */
/* 800352B0 size 0x4B0 proven: 38 condition ids */
#include "wb/engine.h"

typedef struct CardRecord { u16 number; u16 kind; u16 index; } CardRecord;
typedef struct MonsterRecord { u8 unk0[0xC]; s16 attack; } MonsterRecord;
typedef struct MonsterView { u8 unk0[0x1A4]; s32 attack; } MonsterView;
typedef struct DuelConditionView {
    u8 unk0[0x238];
    s16 effect6Level;  /* 0x238 */
    u8 unk23A[0x4C];
    s16 magicHit;      /* 0x286, 1 life points hit, 2 monster hit */
    s16 monsterResult; /* 0x288 */
} DuelConditionView;
extern void *gCardInfo;
CardRecord *CardInfo_GetCard(void *cardInfo, s32 card);
MonsterRecord *CardInfo_GetMonster(void *cardInfo, s32 index);
Racer *RaceManager_GetRacer(RaceManager *manager, s32 index);
s32 Racer_GetRank(Racer *racer);
s16 Racer_GetPendingMagicType(Racer *racer);
s32 Racer_IsMonsterSynchro(Racer *racer);
s32 RaceMonster_GetPreviousCard(void *monster);
s16 RaceMonster_GetMonsterType(void *monster);
s16 RaceMonster_GetCardType(void *monster);
s32 RaceMonster_IsSynchro(void *monster);

#define VIEW(self) ((DuelConditionView *)(self))

/* Tests one condition of a card and returns 1 when it is true. kind chooses the test, value is the number to
 * compare with, racerNo the other racer. Unknown kinds are always true. */
s32 RacerDuel_CheckCondition(RacerDuel *self, s32 kind, s32 value, s32 racerNo) {
    s32 result = 0;
    Racer *racer = RaceManager_GetRacer(self->raceManager, racerNo);
    s32 racerCount = self->raceManager->racerCount;

    switch (kind) {
    /* 1 and 2: first value of the event at least / at most value. */
    case 1:
        if (self->eventData != NULL && self->eventData[0] >= value) {
            result = 1;
        }
        break;
    case 2:
        if (self->eventData != NULL && self->eventData[0] <= value) {
            result = 1;
        }
        break;
    /* Not a real test: it only stores value for effect 6. */
    case 3:
        VIEW(self)->effect6Level = value;
        result = 1;
        break;
    case 4:
        result = 1;
        break;
    /* 5: the monster that was there before had this card number. */
    case 5:
        if (self->fieldMonster >= 0) {
            s32 card = RaceMonster_GetPreviousCard(self->monster);

            if (card == value) {
                result = 1;
            }
        }
        break;
    /* 6: own monster is a Dragon. 7: own monster is a Synchro. */
    case 6:
        if (self->fieldMonster >= 0 && RaceMonster_GetMonsterType(self->monster) == 0) {
            result = 1;
        }
        break;
    case 7:
        if (self->fieldMonster >= 0 && RaceMonster_GetCardType(self->monster) == 3) {
            result = 1;
        }
        break;
    /* 32: a certain monster is on the field; -1 = any. */
    case 32:
        if ((value == -1 && self->fieldMonster >= 0) || (value >= 0 && self->fieldMonster == value)) {
            result = 1;
        }
        break;
    /* 8: no monster on the field. */
    case 8:
        if (self->fieldMonster < 0) {
            result = 1;
        }
        break;
    /* 9 to 13 compare the place in the race: equal, value or better, value or worse, not equal, last. Always true with one racer. */
    case 9:
        if (racerCount == 1 || value == Racer_GetRank(self->racer) + 1) {
            result = 1;
        }
        break;
    case 10:
        if (racerCount == 1 || Racer_GetRank(self->racer) + 1 <= value) {
            result = 1;
        }
        break;
    case 11:
        if (racerCount == 1 || Racer_GetRank(self->racer) + 1 >= value) {
            result = 1;
        }
        break;
    case 12:
        if (racerCount == 1 || value != Racer_GetRank(self->racer) + 1) {
            result = 1;
        }
        break;
    case 13:
        if (racerCount == 1 || racerCount == Racer_GetRank(self->racer) + 1) {
            result = 1;
        }
        break;
    /* 14 and 15: attack of the monster in the event at least / at most value. */
    case 14:
        if (self->eventData != NULL) {
            CardRecord *card = CardInfo_GetCard(gCardInfo, self->eventData[2]);

            if (card != NULL && CardInfo_GetMonster(gCardInfo, card->index)->attack >= value) {
                result = 1;
            }
        }
        break;
    case 15:
        if (self->eventData != NULL) {
            CardRecord *card = CardInfo_GetCard(gCardInfo, self->eventData[2]);

            if (card != NULL && CardInfo_GetMonster(gCardInfo, card->index)->attack <= value) {
                result = 1;
            }
        }
        break;
    /* 16 and 17: number of counters at least / at most value. */
    case 16:
        if (self->dCounter >= value) {
            result = 1;
        }
        break;
    case 17:
        if (self->dCounter <= value) {
            result = 1;
        }
        break;
    /* 18 to 24: the kind of magic the other racer is about to play (0 to 6). */
    case 18:
        if (Racer_GetPendingMagicType(racer) == 0) {
            result = 1;
        }
        break;
    case 19:
        if (Racer_GetPendingMagicType(racer) == 1) {
            result = 1;
        }
        break;
    case 20:
        if (Racer_GetPendingMagicType(racer) == 2) {
            result = 1;
        }
        break;
    case 21:
        if (Racer_GetPendingMagicType(racer) == 3) {
            result = 1;
        }
        break;
    case 22:
        if (Racer_GetPendingMagicType(racer) == 4) {
            result = 1;
        }
        break;
    case 23:
        if (Racer_GetPendingMagicType(racer) == 5) {
            result = 1;
        }
        break;
    case 24:
        if (Racer_GetPendingMagicType(racer) == 6) {
            result = 1;
        }
        break;
    /* 25: flag 0x2000, which is cleared when the magic has been carried out. */
    case 25:
        if (self->flags & 0x2000) {
            result = 1;
        }
        break;
    /* 26: the other racer has a Synchro monster. 27: this racer has one. */
    case 26:
        if (Racer_IsMonsterSynchro(RaceManager_GetRacer(self->raceManager, racerNo))) {
            result = 1;
        }
        break;
    case 27:
        if (self->fieldMonster >= 0 && RaceMonster_IsSynchro(self->monster)) {
            result = 1;
        }
        break;
    /* 28 and 29: number of hand cards at most / at least value. */
    case 28:
        if (self->handCount <= value) {
            result = 1;
        }
        break;
    case 29:
        if (self->handCount >= value) {
            result = 1;
        }
        break;
    /* 30 and 31: current attack of the own monster at least / at most value. */
    case 30:
        if (self->fieldMonster >= 0 && ((MonsterView *)self->monster)->attack >= value) {
            result = 1;
        }
        break;
    case 31:
        if (self->fieldMonster >= 0 && ((MonsterView *)self->monster)->attack <= value) {
            result = 1;
        }
        break;
    /* 33 and 34: life points at least / at most value. */
    case 33:
        if (self->lifePoints >= value) {
            result = 1;
        }
        break;
    case 34:
        if (self->lifePoints <= value) {
            result = 1;
        }
        break;
    /* 35: the hit being handled (shot or magic) struck the monster. 36: it struck life points. */
    case 35:
        if (VIEW(self)->magicHit == 2) {
            result = 1;
        }
        break;
    case 36:
        if (VIEW(self)->magicHit == 1) {
            result = 1;
        }
        break;
    /* 37: result of the last fight stored in monsterResult is 1. */
    case 37:
        if (VIEW(self)->monsterResult == 1) {
            result = 1;
        }
        break;
    default:
        result = 1;
        break;
    }
    return result;
}
