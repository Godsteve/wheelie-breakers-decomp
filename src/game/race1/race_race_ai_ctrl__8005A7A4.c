/* game/race1/race_race_ai_ctrl__8005A7A4.c: CRaceAICtrl_TryPlayCard. Belongs to game/race1/race_race_ai_ctrl.c, kept apart because its declarations differ from its neighbours'. */
/* 8005A7A4 size 0x304 proven: plays the hand card with the highest .apr priority total */
#include "wb/race1.h"

#pragma use_lmw_stmw off
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
/* state that the AI drivers share */
typedef struct AIShared {
    u8 unk0[0x8];
    u8 spellUsed; /* 0x8 */
} AIShared;
typedef struct CRaceAICtrlCards {
    u8 unk0[0x144];
    f32 summonWait; /* 0x144 */
    u8 unk148[0x48];
    AIShared *shared; /* 0x190 */
    u8 unk194[0x4];
    void *aiCard; /* 0x198 AICardData */
    u8 unk19C[0x10];
    f32 cardCooldown; /* 0x1AC */
} CRaceAICtrlCards;
typedef struct RacerDuelHand {
    u8 unk0[0x86];
    s16 handCount; /* 0x86 */
} RacerDuelHand;

extern const f32 sAICardCooldowns[];

s32 RacerDuel_GetHandCard(RacerDuelHand *self, s32 slot);
s32 RacerDuel_CanUseHandCard(RacerDuelHand *self, s32 slot);
s32 RacerDuel_GetHandCardType(RacerDuelHand *self, s32 slot);
s32 RacerDuel_AreTargetsReady(RacerDuelHand *self, s16 cardId, s32 a);
void RacerDuel_UseHandCard(RacerDuelHand *self, s32 slot, s32 force);
s32 AIPriority_IsCardForbidden(void *self, s32 cardId);
s32 AIPriority_GetCardScore(void *self, s32 cardId);

/* plays the card with the best score; 0 if no card can be played */
s32 CRaceAICtrl_TryPlayCard(CRaceAICtrlCards *self, RacerDuelHand *duel) {
    s32 count = duel->handCount;
    s32 i;
    s32 j;
    s32 usable;
    s32 type;
    s32 same;
    s32 best;
    s32 bestScore;
    s32 score[6];
    s32 card[6];
    u8 forbidden[8];

    for (i = 0; i < count; i++) {
        card[i] = RacerDuel_GetHandCard(duel, i);
        if (i > 0) {
            for (j = 0; j < i; j++) {
                if (card[i] == card[j]) {
                    forbidden[i] = forbidden[j];
                }
            }
        }
        if (RacerDuel_CanUseHandCard(duel, i)) {
            usable = 1;
            type = RacerDuel_GetHandCardType(duel, i);

            if ((type == 0 && self->summonWait > 0.0f) || (type == 1 && (self->shared->spellUsed || !RacerDuel_AreTargetsReady(duel, card[i], 1)))) {
                usable = 0;
            }
            if (usable) {
                forbidden[i] = AIPriority_IsCardForbidden(self->aiCard, card[i]);
            } else {
                forbidden[i] = 1;
            }
        } else {
            forbidden[i] = 1;
        }
    }
    for (i = 0; i < count; i++) {
        if (!forbidden[i]) {
            same = -1;

            if (i > 0) {
                for (j = 0; j < i; j++) {
                    if (card[i] == card[j]) {
                        same = j;
                        break;
                    }
                }
            }
            if (same >= 0) {
                score[i] = score[same];
            } else {
                score[i] = AIPriority_GetCardScore(self->aiCard, card[i]);
            }
        } else {
            score[i] = -1;
        }
    }
    best = -1;
    bestScore = -10000;

    for (i = 0; i < count; i++) {
        if (!forbidden[i] && bestScore < score[i]) {
            best = i;
            bestScore = score[i];
        }
    }
    if (best >= 0) {
        switch (RacerDuel_GetHandCardType(duel, best)) {
        case 0:
            RacerDuel_UseHandCard(duel, best, 0);
            self->cardCooldown = sAICardCooldowns[0];
            break;
        case 1:
            RacerDuel_UseHandCard(duel, best, 0);
            self->cardCooldown = sAICardCooldowns[0];
            self->shared->spellUsed = 1;
            break;
        case 2:
            RacerDuel_UseHandCard(duel, best, 0);
            self->cardCooldown = sAICardCooldowns[0];
            break;
        }
        return 1;
    }
    return 0;
}
