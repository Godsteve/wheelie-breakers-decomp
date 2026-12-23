/* game/engine/race_racer_duel__8003CD28.c: RacerDuel_TryDestinyDraw. Belongs to game/engine/race_racer_duel.c, kept apart because its declarations differ from its neighbours'. */
/* 8003CD28 size 0x2C4 proven: once, low life, last rank */
#include "wb/engine.h"

#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
typedef struct DeckData { u8 unk0[0x36]; s16 destinyCards[1]; } DeckData;
typedef struct RaceMonsterView { u8 unk0[0x1A4]; s32 attack; } RaceMonsterView;
s32 RaceManager_GetSetupFlag29(RaceManager *manager);
u32 Racer_GetFlags(Racer *racer);
s32 RaceRanking_GetRacerAtPlace(void *ranking, s32 place);
f32 RaceRanking_GetTotalDistance(void *ranking, s32 racer);
s32 Racer_GetRank(Racer *racer);
s16 RaceManager_GetMaxMonsterAttack(RaceManager *manager);
s32 Random_Get(void);
s32 RacerDuel_SearchDeck(RacerDuel *self, s32 field, s32 value);
s32 RaceVoice_Request(void *voice, s16 racerIndex, s16 line, u8 force);


static inline s16 GetFieldAttack(RacerDuel *self) {
    s16 attack = 0;

    if (self->fieldMonster >= 0) {
        attack = ((RaceMonsterView *)self->monster)->attack;
    }
    return attack;
}

static inline void ShowMessage(RacerDuel *self, s32 message) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (self->showMessages[i] == -1) {
            self->showMessages[i] = message;
            break;
        }
    }
}

static inline s16 GetDestinyCard(RacerDuel *self) {
    s32 cardCount = 1;
    s32 index = Random_Get() % cardCount;

    return (*(DeckData **)self->unk4C)->destinyCards[index];
}

/* Tries a Destiny Draw: once per race, a racer who is in trouble gets his destiny card from the deck. Every bad
 * sign gives a point, and enough points (unk136, normally 10) make it happen. Returns 1 when it worked. */
s32 RacerDuel_TryDestinyDraw(RacerDuel *self) {
    s32 i;
    s16 maxAttack;
    void *ranking;
    s32 rank;
    s32 racerCount;
    s32 result;
    f32 leaderDistance;
    s16 attack;
    s32 points;

    /* Not when the rule is switched off, was used already, or while driving the wrong way (0x80). */
    if (!RaceManager_GetSetupFlag29(self->raceManager)) {
        return 0;
    }
    if (self->destinyDrawUsed) {
        return 0;
    }
    if (Racer_GetFlags(self->racer) & 0x80) {
        return 0;
    }
    points = 0;
    ranking = self->raceManager->ranking;
    leaderDistance = RaceRanking_GetTotalDistance(ranking, RaceRanking_GetRacerAtPlace(ranking, 0));
    /* More than 500 units behind the leader. */
    if (leaderDistance - RaceRanking_GetTotalDistance(ranking, self->racerIndex) > 500.0f) {
        points = 1;
    }
    /* Almost no cards in the hand. */
    if (self->handCount <= 1) {
        points++;
    }
    {
        s32 hasLow = 0;

        for (i = 0; i < self->handCount; i++) {
            /* No card with a number below 0x20 in the hand. */
            if (self->hand[i] < 0x20) {
                hasLow = 1;
                break;
            }
        }
        if (!hasLow) {
            points++;
        }
    }
    racerCount = self->raceManager->racerCount;
    rank = Racer_GetRank(self->racer);
    /* In the rear half of the field. */
    if (rank >= racerCount / 2) {
        points++;
    }
    /* Little life, no monster, no Destiny Draw so far (flag 0x20), few counters, no set traps. */
    if (self->lifePoints <= 1000) {
        points++;
    }
    if (self->fieldMonster < 0) {
        points++;
    }
    if (!(self->flags & 0x20)) {
        points++;
    }
    if (self->dCounter <= 2) {
        points++;
    }
    if (self->setCount == 0) {
        points++;
    }
    maxAttack = RaceManager_GetMaxMonsterAttack(self->raceManager);
    attack = GetFieldAttack(self);
    /* The strongest monster in the race has over 500 more attack than the own one. */
    if (maxAttack - 500 > attack) {
        points++;
    }
    /* Last place gives one more point. */
    if (rank == racerCount - 1) {
        points++;
    }
    result = 0;
    /* Card effect 48 changes the number of points that are needed. */
    if (points >= self->unk136 + self->effect48Value) {
        if (RacerDuel_SearchDeck(self, 4, GetDestinyCard(self))) {
            result = 1;
            self->destinyDrawUsed = 1;
            self->flags |= 0x20;
            if (self->raceManager->soundEnabled && self->racer->soundEnabled) {
                /* Voice kind 2 and message 1: Destiny Draw. */
                RaceVoice_Request(self->telop, self->racerIndex, 2, 0);
            }
            ShowMessage(self, 1);
        }
    }
    return result;
}
