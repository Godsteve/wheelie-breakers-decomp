/* game/engine/race_racer_duel__800396C4.c: RacerDuel_UpdateCardHud. Belongs to game/engine/race_racer_duel.c, kept apart because its declarations differ from its neighbours'. */
/* 800396C4 size 0xD78 tested: hand cards, playable marks and costs | live: off: discarded cards stay in the picture; on: they go */
#include "wb/engine.h"

#pragma use_lmw_stmw off
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/nw4r_vec3.h"
extern "C" {
typedef struct RaceDeckHud {
    u8 unk0[0x60];
    VEC3 position; /* 0x60 */
} RaceDeckHud;
typedef struct RaceHud {
    s32 viewCount;         /* 0x0 */
    void *card[4];         /* 0x4 RaceCardHud */
    void *life[4];         /* 0x14 RaceLifeHud */
    void *gauge[4];        /* 0x24 RaceGaugeHud */
    void *monster[4];      /* 0x34 RaceMonsterHud */
    void *notice[4];       /* 0x44 RaceNoticeHud */
    RaceDeckHud *deck[4];  /* 0x54 */
} RaceHud;
typedef struct CardRecord {
    u16 number;
    u16 kind; /* 0 monster, 1 magic, 2 trap */
    u16 index;
} CardRecord;
typedef struct MonsterRecord {
    u8 unk0[4];
    s16 kind;               /* 0x4 */
    u8 unk6[0xC];
    s16 summonCost;         /* 0x12 */
    s16 attackCost;         /* 0x14 */
    u8 unk16[2];
    s16 attribute;          /* 0x18 */
    u8 unk1A[0xC];
    s16 triggerA;           /* 0x26 */
    s16 triggerB;           /* 0x28 */
    s16 effectType[2];      /* 0x2A */
    s16 effectValue[2];     /* 0x2E */
    s16 effectValueKind[2]; /* 0x32 */
    u8 unk36[6];
    s16 conditionType;      /* 0x3C */
    s16 conditionValue;     /* 0x3E */
} MonsterRecord;
typedef struct MagicRecord {
    u8 unk0[4];
    s16 icon; /* 0x4 */
} MagicRecord;
typedef struct TrapRecord {
    u8 unk0[2];
    s16 icon; /* 0x2 */
} TrapRecord;
typedef struct MonsterView {
    u8 unk0[0x1A4];
    s32 attack;  /* 0x1A4 */
    u8 unk1A8[4];
    s32 defense; /* 0x1AC */
} MonsterView;
/* fields of RacerDuel that the shared header does not name yet */
typedef struct CardHudView {
    u8 unk0[0x30];
    VEC3 deckPosition;     /* 0x30 where drawn cards start */
    u8 unk3C[0x8C];
    s16 handRemovedCount;  /* 0xC8 */
    u8 unkCA[0x22];
    s16 setRemovedCount;   /* 0xEC */
    u8 unkEE[0x14A];
    s16 effect6Level;      /* 0x238 */
    u8 unk23A[0x16];
    u16 deckFlags;         /* 0x250 1 card drawn, 2 number shown, 4 hand full */
    s16 deckTimer;         /* 0x252 */
    u8 unk254[0x198];
    u32 monsterHudFlags;   /* 0x3EC 1 opened, 2 ready to attack, 0x10 sound played */
    u8 unk3F0[0x84];
    s32 drawnCount;        /* 0x474 */
    s16 drawnCards[10];    /* 0x478 */
} CardHudView;
#define VIEW(self) ((CardHudView *)(self))

extern void *gCardInfo;
extern void *gSoundManager;
extern void *g_sceneManager;
extern const f32 lbl_803B2FA8; /* default volume 1.0 */
void SoundManager_Play(void *manager, s32 sound, s32 *handle, s32 a, s32 b, f32 volume, f32 pitch);
void *SceneManager_GetLayer(void *sceneManager, s32 layer);
void SceneLayer_GetViewport(void *layer, s32 *x, s32 *y, s32 *width, s32 *height);
CardRecord *CardInfo_GetCard(void *cardInfo, s32 card);
MonsterRecord *CardInfo_GetMonster(void *cardInfo, s32 index);
MagicRecord *CardInfo_GetMagic(void *cardInfo, u16 index);
TrapRecord *CardInfo_GetTrap(void *cardInfo, u16 index);
s32 RacerDuel_CheckCondition(RacerDuel *self, s32 kind, s32 value, s32 racer);
s32 RacerDuel_CalcEffectValue(RacerDuel *self, s32 value, s32 kind, s32 target, s32 source);
void RaceCardHud_SetHandCard(void *hud, s32 slot, s32 card);
void RaceCardHud_SetHandCardState(void *hud, s32 slot, s32 state);
void RaceCardHud_ShiftHandCard(void *hud, s32 slot, s32 from);
void RaceCardHud_SetSelectedCardText(void *hud, s32 card);
void RaceCardHud_SetCostInfo(void *hud, s32 slot, s32 type, s32 usable, s32 kind, s32 cost, s32 costOver, s32 count, s32 countOver);
void RaceCardHud_SetSetCard(void *hud, s32 slot, s32 card);
void RaceCardHud_SetSetCardState(void *hud, s32 slot, s32 state);
void RaceDeckHud_SetNumber(RaceDeckHud *hud, s32 number);
void RaceDeckHud_SetState(RaceDeckHud *hud, u32 state);
s32 RaceDeckHud_IsAnimEnd(RaceDeckHud *hud, s32 part);
void RaceDeckHud_SetDrawnCard(RaceDeckHud *hud, s32 frame);
void RaceMonsterHud_SetState(void *hud, s32 state);
void RaceMonsterHud_SetNumber(void *hud, s32 row, s32 value, s32 colour);
void RaceMonsterHud_SetGauge(void *hud, s32 shown, f32 ratio);
void RaceMonsterHud_SetPos(void *hud, const VEC3 *position);
s32 RaceMonster_IsSummoned(void *monster);
s16 RaceMonster_GetAttackBonus(void *monster);
s16 RaceMonster_GetDefenseBonus(void *monster);
f32 RaceMonster_GetLifeRatio(void *monster);
VEC3 RaceMonster_GetCenterPosition(void *monster);
s32 RaceManager_WorldToScreen(RaceManager *manager, s16 view, const VEC3 *position, VEC3 *out);
u32 Racer_GetFlags(Racer *racer);

static inline void PlayDuelSound(RacerDuel *self, s32 sound) {
    if (self->raceManager->soundEnabled && !self->raceManager->unkFC && self->racer->soundEnabled) {
        SoundManager_Play(gSoundManager, sound, NULL, 0, 0, lbl_803B2FA8, 1.0f);
    }
}

static inline s16 GetSelfCostReduction(RacerDuel *self, u16 index) {
    MonsterRecord *monster = CardInfo_GetMonster(gCardInfo, index);
    s16 reduction = 0;
    s32 i;

    if (monster->triggerA == 0 && monster->triggerB == 0) {
        for (i = 0; i < 2; i++) {
            if (monster->effectType[i] == 6 && RacerDuel_CheckCondition(self, monster->conditionType, monster->conditionValue, self->racerIndex)) {
                reduction = RacerDuel_CalcEffectValue(self, monster->effectValue[i], monster->effectValueKind[i], self->racerIndex, self->racerIndex);
            }
        }
    }
    return reduction;
}

static inline s32 HasEffect6(RacerDuel *self, MonsterRecord *monster) {
    s32 result = 0;

    if (monster->kind == 3 && self->effect6Value > 0) {
        result = 1;
    }
    return result;
}
static inline s32 IsEffect6Target(RacerDuel *self, MonsterRecord *monster) {
    s32 result = 0;

    if (HasEffect6(self, monster) && VIEW(self)->effect6Level <= monster->summonCost) {
        result = 1;
    }
    return result;
}

static inline s32 IsAttackCostChanged(RacerDuel *self) {
    s32 result = 0;

    if (self->costModifierB != 0) {
        result = 1;
    }
    return result;
}

/* 0 raised, 1 lowered, 2 cannot attack, 3 normal */
static inline s32 GetNumberColour(RacerDuel *self, s32 bonus) {
    if (self->flags & 4) {
        return 2;
    }
    if (bonus == 0) {
        return 3;
    }
    return bonus > 0 ? 0 : 1;
}

static inline void GetScreenPosition(RacerDuel *self, VEC3 position, VEC3 *screen) {
    RaceManager_WorldToScreen(self->raceManager, self->racerIndex, &position, screen);
}

static inline VEC3 GetDeckPosition(RaceDeckHud *hud) {
    return hud->position;
}

static inline RaceDeckHud *GetDeckHud(RaceHud *raceHud, s32 view) {
    return raceHud->deck[view];
}

static inline void *GetMonsterHud(RaceHud *raceHud, s32 view) {
    return raceHud->monster[view];
}

static inline void *GetCardHud(RaceHud *raceHud, s32 view) {
    return raceHud->card[view];
}

/* sends changed cards, costs, the deck and the field monster of a player to the race display */
void RacerDuel_UpdateCardHud(RacerDuel *self, RaceHud *raceHud) {
    void *hud = GetCardHud(raceHud, self->racer->index);
    RaceDeckHud *deckHud;
    void *monsterHud;
    s32 i;

    for (i = 0; i < 6; i++) {
        if (self->handFlags[i] & 0x10000) {
            switch (self->handState[i]) {
            case 1:
                RaceCardHud_SetHandCard(hud, i, self->hand[i]);
                RaceCardHud_SetHandCardState(hud, i, 1);
                self->handFlags[i] &= ~0x20000;
                if (self->raceManager->soundEnabled && !(self->handFlags[i] & 0x200000) && !self->raceManager->unkFC && self->racer->soundEnabled) {
                    SoundManager_Play(gSoundManager, 0x4E5, NULL, 0, 0, lbl_803B2FA8, 1.0f);
                }
                self->handFlags[i] &= ~0x200000;
                break;
            case 2:
                RaceCardHud_SetHandCardState(hud, i, 2);
                self->handFlags[i] &= ~0x20000;
                break;
            case 3:
                RaceCardHud_SetHandCardState(hud, i, 10);
                self->handFlags[i] &= ~0x20000;
                PlayDuelSound(self, 0x4E8);
                break;
            case 4:
                RaceCardHud_SetHandCardState(hud, i, 15);
                PlayDuelSound(self, 0x4E1);
                self->handFlags[i] &= ~0x20000;
                break;
            case 0:
                RaceCardHud_SetHandCard(hud, i, self->hand[i]);
                RaceCardHud_SetHandCardState(hud, i, 4);
                break;
            case 5:
                RaceCardHud_SetHandCardState(hud, i, 11);
                self->handFlags[i] &= ~0x20000;
                break;
            case 6:
                RaceCardHud_SetHandCardState(hud, i, 5);
                self->handFlags[i] &= ~0x20000;
                break;
            case 7:
                RaceCardHud_ShiftHandCard(hud, i, i + 1);
                RaceCardHud_SetHandCard(hud, i, self->hand[i]);
                self->handFlags[i] &= ~0x20000;
                break;
            }
            self->handFlags[i] &= ~0x10000;
        }
    }
    if (VIEW(self)->handRemovedCount > 0) {
        s32 i;

        for (i = 0; i < VIEW(self)->handRemovedCount; i++) {
            if (i + self->handCount < 6) {
                RaceCardHud_SetHandCardState(hud, i + self->handCount, 0);
            }
        }
        VIEW(self)->handRemovedCount = 0;
    }
    if (self->handCursor >= 0 && self->handCursor < 6) {
        if (!(self->handFlags[self->handCursor] & 0x20000) && self->handState[self->handCursor] == 0) {
            RaceCardHud_SetHandCardState(hud, self->handCursor, 3);
            self->handFlags[self->handCursor] |= 0x20000;
            RaceCardHud_SetSelectedCardText(hud, self->hand[self->handCursor]);
            if (self->prevHandCursor >= 0) {
                PlayDuelSound(self, 0x4E6);
            }
        }
    } else {
        RaceCardHud_SetSelectedCardText(hud, -1);
    }
    if (self->prevHandCursor >= 0 && self->prevHandCursor < 6) {
        RaceCardHud_SetHandCardState(hud, self->prevHandCursor, 4);
        self->handFlags[self->prevHandCursor] &= ~0x20000;
        self->prevHandCursor = -1;
    }
    if (self->handCursor >= 0 && self->handCursor < 6) {
        void *cardInfo = gCardInfo;
        CardRecord *card = CardInfo_GetCard(cardInfo, self->hand[self->handCursor]);

        if (card != NULL) {
            if (card->kind == 0) {
                MonsterRecord *monster = CardInfo_GetMonster(cardInfo, card->index);
                s16 reduction = GetSelfCostReduction(self, card->index);
                s16 summonCost = monster->summonCost - self->costModifierA - reduction;
                s16 attackCost;

                if (IsEffect6Target(self, monster)) {
                    summonCost -= self->effect6Value;
                }
                if (summonCost < 0) {
                    summonCost = 0;
                }
                attackCost = monster->attackCost - self->costModifierB;
                if (attackCost < 0) {
                    attackCost = 0;
                }
                RaceCardHud_SetCostInfo(hud, self->handCursor, card->kind, monster->kind == 4, monster->attribute, attackCost, IsAttackCostChanged(self), summonCost, monster->summonCost > summonCost);
            } else if (card->kind == 1) {
                MagicRecord *magic = CardInfo_GetMagic(cardInfo, card->index);

                RaceCardHud_SetCostInfo(hud, self->handCursor, card->kind, 0, magic->icon, -1, 0, -1, 0);
            } else {
                TrapRecord *trap = CardInfo_GetTrap(cardInfo, card->index);

                RaceCardHud_SetCostInfo(hud, self->handCursor, card->kind, 0, trap->icon, -1, 0, -1, 0);
            }
        }
    }
    {
        s32 i;

        for (i = 0; i < 3; i++) {
            if (self->setFlags[i] & 0x10000) {
                switch (self->setState[i]) {
                case 1:
                    RaceCardHud_SetSetCard(hud, i, self->setCards[i]);
                    RaceCardHud_SetSetCardState(hud, i, 2);
                    PlayDuelSound(self, 0x4E7);
                    break;
                case 2:
                    RaceCardHud_SetSetCardState(hud, i, 1);
                    break;
                case 3:
                    RaceCardHud_SetSetCardState(hud, i, 4);
                    break;
                case 4:
                    RaceCardHud_SetSetCardState(hud, i, 7);
                    PlayDuelSound(self, 0x4E1);
                    break;
                case 5:
                    RaceCardHud_SetSetCardState(hud, i, 5);
                    break;
                case 6:
                    RaceCardHud_SetSetCard(hud, i, self->setCards[i]);
                    RaceCardHud_SetSetCardState(hud, i, 2);
                    break;
                }
                self->setFlags[i] &= ~0x10000;
            }
        }
    }
    if (VIEW(self)->setRemovedCount > 0) {
        s32 i;

        for (i = 0; i < VIEW(self)->setRemovedCount; i++) {
            if (i + self->setCount < 3) {
                RaceCardHud_SetSetCardState(hud, i + self->setCount, 0);
            }
        }
        VIEW(self)->setRemovedCount = 0;
    }
    deckHud = GetDeckHud(raceHud, self->racerIndex);
    RaceDeckHud_SetNumber(deckHud, self->deckCount - self->deckPos);
    VIEW(self)->deckPosition = GetDeckPosition(deckHud);
    if (VIEW(self)->deckFlags & 1) {
        VIEW(self)->deckFlags |= 2;
        VIEW(self)->deckFlags &= ~1;
        VIEW(self)->deckTimer = 120;
        RaceDeckHud_SetState(deckHud, 3);
    } else if (VIEW(self)->deckFlags & 2) {
        if (--VIEW(self)->deckTimer < 0) {
            RaceDeckHud_SetState(deckHud, 2);
            VIEW(self)->deckFlags &= ~2;
        }
    }
    if (self->deckPos < self->deckCount) {
        if (self->handCount >= 6) {
            if (!(VIEW(self)->deckFlags & 4)) {
                VIEW(self)->deckFlags |= 4;
                RaceDeckHud_SetState(deckHud, 5);
            }
        } else if (VIEW(self)->deckFlags & 4) {
            VIEW(self)->deckFlags &= ~4;
            RaceDeckHud_SetState(deckHud, 4);
        }
    } else if (VIEW(self)->deckFlags & 4) {
        VIEW(self)->deckFlags &= ~4;
        RaceDeckHud_SetState(deckHud, 4);
    }
    if (VIEW(self)->drawnCount > 0 && RaceDeckHud_IsAnimEnd(deckHud, 3)) {
        s32 i;

        RaceDeckHud_SetDrawnCard(deckHud, VIEW(self)->drawnCards[0]);
        RaceDeckHud_SetState(deckHud, 7);
        for (i = 0; i < VIEW(self)->drawnCount - 1; i++) {
            VIEW(self)->drawnCards[i] = VIEW(self)->drawnCards[i + 1];
        }
        if (--VIEW(self)->drawnCount < 0) {
            VIEW(self)->drawnCount = 0;
        }
        VIEW(self)->drawnCards[VIEW(self)->drawnCount] = -1;
    }
    monsterHud = GetMonsterHud(raceHud, self->racerIndex);
    if (self->fieldMonster >= 0 && RaceMonster_IsSummoned(self->monster)) {

        if (!(VIEW(self)->monsterHudFlags & 1)) {
            RaceMonsterHud_SetState(monsterHud, 1);
            VIEW(self)->monsterHudFlags |= 1;
        }
        if (!(self->flags & 4)) {
            if (!(VIEW(self)->monsterHudFlags & 2)) {
                RaceMonsterHud_SetState(monsterHud, 2);
                VIEW(self)->monsterHudFlags |= 2;
                if (!(VIEW(self)->monsterHudFlags & 0x10) && self->raceManager->soundEnabled && self->racer->soundEnabled && !self->raceManager->unkFC) {
                    SoundManager_Play(gSoundManager, 0x4F2, NULL, 0, 0, lbl_803B2FA8, 1.0f);
                    VIEW(self)->monsterHudFlags |= 0x10;
                }
            }
        } else {
            VIEW(self)->monsterHudFlags &= ~0x10;
            if (VIEW(self)->monsterHudFlags & 2) {
                RaceMonsterHud_SetState(monsterHud, 3);
                VIEW(self)->monsterHudFlags &= ~2;
            }
        }
        {
            s32 attack = ((MonsterView *)self->monster)->attack;

            RaceMonsterHud_SetNumber(monsterHud, 0, attack, GetNumberColour(self, RaceMonster_GetAttackBonus(self->monster)));
        }
        {
            s32 defense = ((MonsterView *)self->monster)->defense;

            RaceMonsterHud_SetNumber(monsterHud, 1, defense, GetNumberColour(self, RaceMonster_GetDefenseBonus(self->monster)));
        }
        RaceMonsterHud_SetGauge(monsterHud, 1, RaceMonster_GetLifeRatio(self->monster));
        VEC3 center = RaceMonster_GetCenterPosition(self->monster);
        VEC3 screen;
        GetScreenPosition(self, center, &screen);
        if (!(Racer_GetFlags(self->racer) & 0x1000)) {
            s32 x;
            s32 y;
            s32 width;
            s32 height;

            SceneLayer_GetViewport(SceneManager_GetLayer(g_sceneManager, self->racer->index + 10), &x, &y, &width, &height);
            if (screen.z < y + 50) {
                screen.z = y + 50;
            } else if (screen.z > y + height - 50) {
                screen.z = y + height - 50;
            }
            if (screen.x < x + 60) {
                screen.x = x + 60;
            } else if (screen.x > x + width - 60) {
                screen.x = x + width - 60;
            }
            RaceMonsterHud_SetPos(monsterHud, &screen);
        } else {
            RaceMonsterHud_SetState(monsterHud, 0);
            VIEW(self)->monsterHudFlags &= ~7;
        }
    } else {
        RaceMonsterHud_SetState(monsterHud, 0);
        RaceMonsterHud_SetGauge(monsterHud, 0, 1.0f);
        VIEW(self)->monsterHudFlags = 0;
    }
}
}
#pragma cplusplus reset
