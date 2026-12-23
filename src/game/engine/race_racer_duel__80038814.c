/* game/engine/race_racer_duel__80038814.c: RacerDuel_ReturnMonsterToDeck. Belongs to game/engine/race_racer_duel.c, kept apart because its declarations differ from its neighbours'. */
/* 80038814 size 0x20C proven: puts the card back and shuffles */
#include "wb/engine.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/vec_r3b.h"
extern "C" {
struct MonsterView {
    u8 unk0[0x18C];
    s32 cardId; /* 0x18C, -1 none */
};
struct DuelView {
    void *resource;
    void *telop;
    Racer *racer;
    MonsterView *monster; /* 0x0C */
    RaceManager *raceManager;
    u8 unk14[0x18];
    Effect *effect;    /* 0x2C */
    VEC3 effectPos;    /* 0x30 */
    u8 unk3C[0x14];
    s16 deck[25];      /* 0x50 */
    s16 deckCount;     /* 0x82 */
    s16 deckPos;       /* 0x84 */
    u8 unk86[0x1BE];
    s16 fieldMonster;  /* 0x244 */
    u8 unk246[0xA];
    u16 unk250;        /* 0x250 */
};
extern EffectManager *g_effectManager;
s32 RaceMonster_IsDestroying(MonsterView *self);
void RaceMonster_RequestRelease(MonsterView *self);
void RacerDuel_ShuffleCards(DuelView *self, s16 *out, const s16 *cards, s16 count);
void *RaceResource_GetCommonEffectHandle(void *self, s32 cardNo);
Effect *Effect_dtor(Effect *self, s16 inCharge);
Effect *EffectManager_CreateEffect(EffectManager *self, void *handle);
void Effect_SetScale(Effect *self, VEC3 scale);
void Effect_SetPos(Effect *self, VEC3 pos);
void Effect_SetRot(Effect *self, VEC3 rot);

/* puts the monster on the field back into the deck and shuffles the rest of the deck */
void RacerDuel_ReturnMonsterToDeck(DuelView *self) {
    s32 isDestroying = 0;
    s32 card = self->fieldMonster;
    if (RaceMonster_IsDestroying(self->monster)) {
        isDestroying = 1;
        card = self->monster->cardId;
    }
    if (card >= 0) {
        s16 cards[25];
        s32 count = 1;
        cards[0] = card;
        if (self->deckPos > 0) {
            s16 *next = &cards[1];
            for (s32 i = self->deckPos; i < self->deckCount; i++) {
                *next++ = self->deck[i];
                count++;
            }
            self->deckPos--;
            RacerDuel_ShuffleCards(self, &self->deck[self->deckPos], cards, count);
        }
        self->fieldMonster = -1;
        if (!isDestroying) {
            RaceMonster_RequestRelease(self->monster);
        }
        self->unk250 |= 1;
        void *handle = RaceResource_GetCommonEffectHandle(self->resource, 10);
        if (!self->raceManager->unkFC) {
            if (self->effect != NULL) {
                Effect_dtor(self->effect, 1);
                self->effect = NULL;
            }
            self->effect = EffectManager_CreateEffect(g_effectManager, handle);
            VEC3 pos = self->effectPos;
            f32 scale = 20.0f;
            pos /= scale;
            Effect_SetScale(self->effect, VEC3(scale, scale, scale));
            Effect_SetPos(self->effect, pos);
            Effect_SetRot(self->effect, VEC3(0.0f, 0.0f, 0.0f));
        }
    }
}
}
#pragma cplusplus reset
