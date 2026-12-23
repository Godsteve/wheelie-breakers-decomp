/* game/engine/race_racer_duel_part9.c  0x80038A20-0x80038DB8. File name and borders are suggestions; see docs/regions/engine.md. */
#include "wb/engine.h"

void RaceMonster_FadeOut(void *arg0);
void RacerDuel_ClearLapUsedCards(RacerDuel *self);
void RacerDuel_ClearMonster(RacerDuel *self);
void RacerDuel_CountMonsterDamage(RacerDuel *self);
void RacerDuel_EndMonsterEffects(RacerDuel *self);
s32 RacerDuel_IsPerfect(RacerDuel *self);
void RacerDuel_RemoveEffect(RacerDuel *, s32);
void RacerDuel_SetFlag1000000(RacerDuel *self, s32 arg1);
void RacerDuel_SetFlag80000(RacerDuel *self, s32 arg1);
s32 fn_80038B28(void);

/* 80038A20 size 0xB8 proven: counter 294 and flag 0x800000 */
#pragma push
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
void CRaceCardMotion_Stop(void *motion);
void RacerDuel_StartBarrierEffect(RacerDuel *self, s16 type);
extern s16 lbl_803B11BA;

static inline void StopBarriers(RacerDuel *self, s32 type) {
    s32 i;

    for (i = 0; i < 2; i++) {
        if (self->barrierTypes[i] == type) {
            self->barrierTypes[i] = 0;
            CRaceCardMotion_Stop(self->barrierModels[i]);
        }
    }
}

/* Switches the barrier that stops the field monster from attacking on or off (effect 21). Several can overlap,
 * so they are counted. */
void RacerDuel_SetBarrier(RacerDuel *self, s32 enable) {
    if (enable) {
        self->barrierCount++;
        /* Flag 0x800000 = the monster may not attack. */
        self->flags |= 0x800000;
        RacerDuel_StartBarrierEffect(self, lbl_803B11BA);
        return;
    }
    self->barrierCount--;
    /* The last one has ended: remove the flag and the picture. */
    if (self->barrierCount <= 0) {
        self->barrierCount = 0;
        self->flags &= ~0x800000;
        StopBarriers(self, 2);
    }
}
#pragma pop

/* 80038AD8 size 0x28 proven: set or clear */
void RacerDuel_SetFlag80000(RacerDuel *self, s32 arg1) {
    if (arg1 != 0) {
        self->flags |= 0x80000;
        return;
    }
    self->flags &= 0xFFF7FFFF;
}

/* 80038B00 size 0x28 proven: set or clear */
void RacerDuel_SetFlag1000000(RacerDuel *self, s32 arg1) {
    if (arg1 != 0) {
        self->flags |= 0x01000000;
        return;
    }
    self->flags &= 0xFEFFFFFF;
}

/* 80038B28 size 0x8 none:  | live: ran only where expected */
s32 fn_80038B28(void) {
    return 1;
}

/* 80038B30 size 0x10 tested: 42C += 1, called from Monster damage code | live: IsPerfect 1, after one CountMonsterDamage 0 */
void RacerDuel_CountMonsterDamage(RacerDuel *self) {
    self->statMonsterDamage += 1;
}

/* 80038B40 size 0x3C tested: statistics 424, 428 and 42C are all zero | live: IsPerfect 1, after one CountMonsterDamage 0 */
s32 RacerDuel_IsPerfect(RacerDuel *self) {
    s32 var_r4;

    var_r4 = 1;
    if ((s32) self->statMonstersLost > 0) {
        var_r4 = 0;
    }
    if ((s32) self->stat428 > 0) {
        var_r4 = 0;
    }
    if ((s32) self->statMonsterDamage > 0) {
        var_r4 = 0;
    }
    return var_r4;
}

/* 80038B7C size 0x44 proven: removes the field monster */
void RacerDuel_ClearMonster(RacerDuel *self) {
    if ((s16) self->fieldMonster >= 0) {
        RaceMonster_FadeOut(self->monster);
        self->fieldMonster = -1;
    }
}

/* 80038BC0 size 0xA0 tested: removes monster-bound effects | live: of 26, 31, 21, 28 only 31 (speed down of the racer) remains */
/* Ends all running effects that work on the monster: type 21 (cannot attack) and types 26 to 29 (attack and
 * defense changes). */
void RacerDuel_EndMonsterEffects(RacerDuel *self) {
    RacerDuel *walk;
    s16 effectType;
    s32 slot;
    s32 remove;

    slot = 0;
    /* The pointer moves on by 0xC bytes per round, so effects[0] is always the next of the 20 effects. */
    walk = self;
    do {
        effectType = walk->effects[0].type;
        if (effectType != 0) {
            remove = 0;
            if ((s16) walk->effects[0].time > 0) {
                /* True for 0x15 and for 0x1A to 0x1D. */
                if (effectType < 0x1A) {
                    if (effectType != 0x15) {

                    } else {
                        goto block_7;
                    }
                } else if (effectType < 0x1E) {
block_7:
                    remove = 1;
                }
                if (remove != 0) {
                    RacerDuel_RemoveEffect(self, slot);
                }
            }
        }
        slot += 1;
        walk = (RacerDuel *)((s8 *)walk + 0xC);
    } while (slot < 0x14);
}

/* 80038C60 size 0x13C proven: assigns effect 800993FC to model 44[2] */
extern s16 lbl_803B11B8;
extern s16 lbl_80244558[5];
typedef struct CardMotion { u8 unk0[0x70]; u8 loop; } CardMotion;
void *MonsterInfo_FindRacerEffect(void *monsterInfo, s16 id);
void CRaceCardMotion_Stop(void *motion);
void CRaceCardMotion_SetParam(void *motion, void *param);
void CRaceCardMotion_Start(void *motion);

/* Shows a barrier effect around the racer. There are two kinds with one place each: kind 1 belongs to card
 * lbl_803B11B8, kind 2 to all others. A running one of the same kind is replaced. */
void RacerDuel_StartBarrierEffect(RacerDuel *self, s16 effectId) {
    void *param = MonsterInfo_FindRacerEffect(((void **)self->resource)[0x548 / 4], effectId);
    s32 type;
    s32 slot;
    s32 i;

    type = 2;
    if (effectId == lbl_803B11B8) {
        type = 1;
    }
    for (i = 0; i < 2; i++) {
        /* Stop the old one of this kind. */
        if (self->barrierTypes[i] == type) {
            self->barrierTypes[i] = 0;
            CRaceCardMotion_Stop(self->barrierModels[i]);
            break;
        }
    }
    slot = 0;
    for (i = 0; i < 2; i++) {
        /* Find a free place. */
        if (self->barrierTypes[i] == 0) {
            slot = i;
            break;
        }
    }
    CRaceCardMotion_Stop(self->barrierModels[slot]);
    CRaceCardMotion_SetParam(self->barrierModels[slot], param);
    CRaceCardMotion_Start(self->barrierModels[slot]);
    for (i = 0; i < 5; i++) {
        /* Five effects from this table are played in a loop. */
        if (effectId == lbl_80244558[i]) {
            ((CardMotion *)self->barrierModels[slot])->loop = 1;
            break;
        }
    }
    if (effectId == lbl_803B11B8) {
        self->barrierTypes[slot] = 1;
    } else {
        self->barrierTypes[slot] = 2;
    }
}

/* 80038D9C size 0x1C tested: clears the once-per-lap bits in SetLap | live: all once-per-lap bits and the destiny draw mark cleared */
void RacerDuel_ClearLapUsedCards(RacerDuel *self) {
    self->usedTrapBits[0] = 0;
    self->usedTrapBits[1] = 0;
    self->usedTrapBits[2] = 0;
    self->usedTrapBits[3] = 0;
    self->destinyDrawUsed = 0;
}
