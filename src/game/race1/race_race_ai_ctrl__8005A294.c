/* game/race1/race_race_ai_ctrl__8005A294.c: CRaceAICtrl_TryMonsterAttack. Belongs to game/race1/race_race_ai_ctrl.c, kept apart because its declarations differ from its neighbours'. */
/* 8005A294 size 0x510 tested: searches a target and attacks | live: 11 attacks in 30 s; off: 0 */
#include "wb/race1.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#pragma use_lmw_stmw off
#include "wb/nw4r_vec3.h"

typedef struct Mtx34 {
    f32 m[3][4];
} Mtx34;
extern "C" {
void *Mtx34_ctor(Mtx34 *self);
void Mtx34_dtor(Mtx34 *self, s32 mode);
VEC3 Mtx34_MultVec(const Mtx34 *self, const VEC3 *vec);
f32 Vec3_Length(VEC3 v);
f32 Vec3_Dot(VEC3 a, VEC3 b);
VEC3 Vec3_Normalize(VEC3 v);
}

typedef struct Racer Racer;
/* how strongly a computer player holds itself back, for one part of the race */
typedef struct AIDifficultyPhase {
    f32 unk0[2]; /* 0x0 */
    f32 speedLimit[4]; /* 0x8 by tier */
    s16 tierValue[4][3]; /* 0x18 */
} AIDifficultyPhase; /* size 0x30 */
typedef struct AIDifficultySet {
    s16 unk0; /* 0x0 */
    s16 unk2; /* 0x2 */
    s16 unk4; /* 0x4 */
    s16 unk6[3]; /* 0x6 */
    AIDifficultyPhase phases[1]; /* 0xC */
} AIDifficultySet; /* size not known */
/* CRaceAICtrl with the fields found so far */
typedef struct CRaceAICtrlEx {
    void **vtable; /* 0x0 */
    void *race; /* 0x4 RaceManager */
    void *racer; /* 0x8 Racer */
    Stage *stage; /* 0xC */
    StagePathCurve *path; /* 0x10 */
    StagePathCurve *outlineLeft; /* 0x14 */
    StagePathCurve *outlineRight; /* 0x18 */
    s32 lane; /* 0x1C */
    u8 autoDrive; /* 0x20 */
    u8 temporary; /* 0x21 */
    u8 unk22[0x2];
    f32 lanePos; /* 0x24 */
    f32 unk28; /* 0x28 */
    f32 ownRadius; /* 0x2C, radius of the own bike */
    f32 unk30; /* 0x30 */
    f32 steer; /* 0x34 */
    f32 steerPart[3]; /* 0x38 */
    f32 throttle; /* 0x44 */
    u8 brake; /* 0x48 */
    u8 unk49; /* 0x49 */
    u8 unk4A; /* 0x4A */
    u8 unk4B;
    VEC3 pos; /* 0x4C */
    VEC3 prevPos; /* 0x58 */
    VEC3 groundPos; /* 0x64 */
    f32 unk70[9]; /* 0x70 */
    VEC3 moveDir; /* 0x94 */
    VEC3 unkA0; /* 0xA0 */
    VEC3 facing; /* 0xAC */
    u8 unkB8[0xC];
    VEC3 lineDir; /* 0xC4 */
    u8 unkD0[0x18];
    VEC3 nextLineDir; /* 0xE8 */
    s32 segment; /* 0xF4 -1 unknown */
    f32 unkF8[3]; /* 0xF8 */
    f32 maxSpeed; /* 0x104 of the machine without help */
    f32 speed; /* 0x108 */
    f32 prevSpeed; /* 0x10C */
    f32 unk110; /* 0x110 */
    f32 unk114; /* 0x114 */
    f32 radius; /* 0x118 */
    f32 turnRate; /* 0x11C */
    f32 turnRatePerFrame; /* 0x120 */
    u8 unk124[0x10];
    f32 unk134; /* 0x134 */
    f32 unk138; /* 0x138 */
    f32 unk13C; /* 0x13C */
    f32 unk140; /* 0x140 */
    f32 unk144; /* 0x144 */
    u8 unk148; /* 0x148 */
    u8 hadFieldMonster; /* 0x149 */
    u8 unk14A[0x2];
    f32 unk14C[3]; /* 0x14C */
    f32 stuckTime; /* 0x158 */
    f32 reverseTime; /* 0x15C */
    f32 unk160; /* 0x160 */
    void *racerByRank[8]; /* 0x164 Racer */
    s32 rank; /* 0x184 */
    f32 framesSinceCard; /* 0x188 */
    u8 cardUsed; /* 0x18C */
    u8 unk18D[0xB];
    void *aiCard; /* 0x198 AICardData */
    s32 racerNo; /* 0x19C */
    AIDifficultySet *difficultySet; /* 0x1A0 */
    s32 phase; /* 0x1A4 */
    s32 tier; /* 0x1A8 */
    f32 cardCooldown; /* 0x1AC */
} CRaceAICtrlEx; /* size not known, at least 0x1B0 */

typedef struct RacerDuel RacerDuel;
/* the parts of the race classes used here */
typedef struct RaceView {
    u8 unk0[0xDC];
    s32 racerCount; /* 0xDC */
} RaceView;
struct RacerView {
    u8 unk0[0x14];
    void *monster; /* 0x14 RaceMonster */
    u8 unk18[0x414];
    VEC3 pos; /* 0x42C */

    VEC3 GetPos() const {
        return pos;
    }
};
typedef struct DuelView {
    u8 unk0[0x86];
    s16 handCount; /* 0x86 */
    u8 unk88[0x1BC];
    s16 attackShotNo; /* 0x244 */
} DuelView;
typedef struct ShotDamage {
    s16 value[4]; /* 0x0 */
    u32 flags; /* 0x8 */
} ShotDamage; /* size 0xC */
struct ShotView {
    u8 unk0[0x24];
    VEC3 vel; /* 0x24 */
    u8 unk30[0xCC];
    RacerView *owner; /* 0xFC */
    u8 unk100[0x14];
    ShotDamage damage; /* 0x114 */

    VEC3 GetVel() const {
        return vel;
    }
    ShotDamage GetDamage() const {
        return damage;
    }
};
typedef struct ShotRecord {
    u8 unk0[0x4];
    s16 moveType; /* 0x4 */
    u8 unk6[0x1A];
    f32 coneAngle; /* 0x20 radians */
    f32 range; /* 0x24 */
} ShotRecord;
typedef struct CardRecord {
    u16 unk0;
    u16 kind; /* 0x2 0 = monster */
    u16 kindIndex; /* 0x4 */
} CardRecord;
typedef struct MonsterRecord {
    s16 unk0[6];
    s16 level; /* 0xC */
} MonsterRecord;
extern "C" {
f32 CosFIdx__Q24nw4r4mathFf(f32 fidx);
}
inline f32 CosF(f32 rad) {
    return CosFIdx__Q24nw4r4mathFf(40.743664f * rad);
}
extern "C" {
extern void *gCardInfo;
extern const f32 sAICardCooldowns[];
s32 RacerDuel_HasFieldMonster(void *duel);
s32 RacerDuel_CanAttack(void *duel);
s32 RacerDuel_GetHandCard(void *duel, s32 slot);
void RacerDuel_RequestAttack(void *duel);
s32 Racer_GetRank(void *racer);
s32 Racer_CanBeTargeted(RacerView *racer);
RacerView *RaceManager_GetRacerByRank(void *race, s32 rank);
ShotView *RaceManager_GetActiveShot(void *race, s32 index);
s16 RaceMonster_GetCardLevel(void *monster);
CardRecord *CardInfo_GetCard(void *cardInfo, s32 card);
MonsterRecord *CardInfo_GetMonster(void *cardInfo, s32 index);
ShotRecord *CardInfo_GetShot(void *cardInfo, s16 index);
void Mtx34_SetRotXYZRad(Mtx34 *self, f32 x, f32 y, f32 z);
f32 CosFIdx__Q24nw4r4mathFf(f32 fidx);

static inline void *GetMonster(RacerView *racer) { return racer->monster; }
static inline void *GetCardInfo() { return gCardInfo; }
/* lets the monster attack when a rival is in its reach and no monster card of a higher level is in the hand.
   Shots of move type 3 need no rival in reach. Returns whether it attacks */
s32 CRaceAICtrl_TryMonsterAttack(CRaceAICtrlEx *self, RacerView *racer, DuelView *duel) {
    VEC3 toTarget;
    s32 rank;
    void *cardInfo;
    s32 shotNo;
    RacerView *other;
    s32 slot;
    void *monster;
    s32 handCount;

    if (!RacerDuel_HasFieldMonster(duel)) {
        return 0;
    }
    if (!RacerDuel_CanAttack(duel)) {
        return 0;
    }
    monster = GetMonster(racer);
    RacerView *target = NULL;

    rank = Racer_GetRank(racer);
    s32 racerCount = ((RaceView *)self->race)->racerCount;

    if (rank <= 0) {
        for (s32 i = rank + 1; i < racerCount; i++) {
            other = RaceManager_GetRacerByRank(self->race, i);

            if (Racer_CanBeTargeted(other)) {
                target = other;
                break;
            }
        }
    } else {
        /* the original counts up here */
        for (s32 i = rank - 1; i >= 0; i++) {
            other = RaceManager_GetRacerByRank(self->race, i);

            if (Racer_CanBeTargeted(other)) {
                target = other;
                break;
            }
        }
    }
    if (target == NULL) {
        return 0;
    }
    cardInfo = GetCardInfo();
    handCount = duel->handCount;
    s32 level = RaceMonster_GetCardLevel(monster);

    for (slot = 0; slot < handCount; slot++) {
        CardRecord *card = CardInfo_GetCard(cardInfo, RacerDuel_GetHandCard(duel, slot));

        if (card->kind == 0 && CardInfo_GetMonster(cardInfo, card->kindIndex)->level > level) {
            return 0;
        }
    }
    ShotRecord *shot = CardInfo_GetShot(gCardInfo, duel->attackShotNo);
    s32 attack = 0;
    s32 backward = 0;

    if (shot->moveType == 3) {
        attack = 1;
        if (rank >= racerCount - 1) {
            for (shotNo = 0; shotNo < 50; shotNo++) {
                ShotView *active = RaceManager_GetActiveShot(self->race, shotNo);

                if (active != NULL && active->owner == racer && active->GetDamage().value[2] >= 0 && active->GetDamage().value[2] < 32) {
                    if (active->GetVel().LenSq() < 0.0001f) {
                        attack = 0;
                        break;
                    }
                }
            }
        }
    } else {
        toTarget = target->GetPos() - self->pos;
        toTarget.y = 0.0f;
        f32 distance = Vec3_Length(toTarget);

        if (distance <= shot->range) {
            if (distance < 0.01f) {
                attack = 1;
            } else {
                VEC3 facing = self->facing;
                f32 cosAngle = CosF(shot->coneAngle);

                facing.y = 0.0f;
                if (facing.LenSq() < 0.0001f) {
                    facing.y = 0.0f;
                    facing.z = 1.0f;
                    facing.x = 0.0f;
                } else {
                    facing = Vec3_Normalize(facing);
                }
                toTarget = Vec3_Normalize(toTarget);
                if (Vec3_Dot(toTarget, facing) >= cosAngle) {
                    attack = 1;
                } else {
                    Mtx34 rot;

                    Mtx34_ctor(&rot);
                    Mtx34_SetRotXYZRad(&rot, 0.0f, 3.1415927f, 0.0f);
                    facing = Mtx34_MultVec(&rot, &facing);
                    if (Vec3_Dot(toTarget, facing) >= cosAngle) {
                        backward = 1;
                        attack = 1;
                    }
                    Mtx34_dtor(&rot, -1);
                }
            }
        }
    }
    if (!attack) {
        return 0;
    }
    RacerDuel_RequestAttack(duel);
    self->unk148 = backward;
    self->cardCooldown = sAICardCooldowns[0];
    return 1;
}
}
#pragma cplusplus reset
