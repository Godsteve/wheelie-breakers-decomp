/* game/story/ai_aipriority__800B2898.c: AIPriority_TestGeometry. Belongs to game/story/ai_aipriority.c, kept apart because its declarations differ from its neighbours'. */
/* 800B2898 size 0x74C tested: test table entry; distance and direction | live: all AI conditions pointed at it, kind 1: it tests racers with AIPriority_IsInArea */
#include "wb/story.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#pragma use_lmw_stmw off
#include "wb/vec_r3e.h"
struct AITestCondition {
    u8 group;       /* 0x0 which racers are looked at */
    u8 number;      /* 0x1 */
    u8 test;        /* 0x2 index in sAIConditionTests */
    u8 kind;        /* 0x3 */
    u16 comparator; /* 0x4 index in sAIComparators; kind 0: distance ahead, kind 1: 0 when the area must hold the racer */
    u16 value;      /* 0x6 */
    u16 unk8;
};
struct RacerView;
struct RacerDuelView {
    u8 unk0[0x86];
    s16 handCount; /* 0x86 */
};
struct StagePathCurve;
struct AITestContext {
    void *raceManager;     /* 0x00 */
    StagePathCurve *curve; /* 0x04 */
    void *unk8[2];
    RacerView *racer;      /* 0x10 the racer that decides */
    RacerDuelView *duel;   /* 0x14 its RacerDuel */
    RacerView *racers[8];  /* 0x18 */
    s32 racerCount;        /* 0x38 */
    s32 unk3C;
    s32 segment;           /* 0x40 course segment of the racer */
    f32 segmentRate;       /* 0x44 place inside the segment, 0 to 1 */
    f32 segmentLength;     /* 0x48 */
    f32 segmentPos;        /* 0x4C length from the start of the segment */
};
struct AITargets {
    RacerView *racers[8]; /* 0x00 */
    s32 count;            /* 0x20 */
    s32 needed;           /* 0x24 how many must pass; negative: only the racer itself may pass */
};
struct RacerView {
    u8 unk0[0x14];
    void *monster; /* 0x14 RaceMonster */
    u8 unk18[0x414];
    VEC3 pos;      /* 0x42C */
    void *GetMonster() const { return monster; }
    VEC3 GetPos() const { return pos; }
};
struct ShotState {
    s32 unk0;
    s16 number; /* 0x4 record of the shot */
    s16 unk6;
    s32 unk8;
};
struct ActiveShot {
    u8 unk0[0x24];
    VEC3 velocity;  /* 0x24 */
    u8 unk30[0xE4];
    ShotState state; /* 0x114 */
    ShotState GetState() const { return state; }
    VEC3 GetVelocity() const { return velocity; }
};
struct CardRecord {
    u16 number; /* 0x0 */
    u16 kind;   /* 0x2 0 monster */
    u16 index;  /* 0x4 */
};
struct MonsterRecord {
    u8 unk0[0x4];
    s16 kind;  /* 0x4 */
    u8 unk6[0x6];
    s16 level; /* 0xC */
};
struct AIArea;
struct BezierPoints { VEC3 point[4]; };
struct Bezier { _VEC3 coeff[4]; };
struct Mtx34 { f32 m[3][4]; };
extern "C" {
extern s32 (*sAIComparators[])(s32 a, s32 b);
extern void *gCardInfo;
void *Bezier_ctor(Bezier *self);
void dtor_8001EF50(Bezier *self, s32 mode);
void Bezier_SetPoints(Bezier *self, const BezierPoints *points);
VEC3 Bezier_GetTangent(const Bezier *self, f32 t);
f32 Bezier_GetLength(const Bezier *self);
f32 Bezier_FindParamByLength(const Bezier *self, f32 length);
void StagePathCurve_GetSegment(StagePathCurve *self, BezierPoints *points, s32 segment, s32 backwards);
s32 StagePathCurve_AddSegment(StagePathCurve *self, s32 segment, s32 step);
void Mtx34_dtor(Mtx34 *self, s32 mode);
VEC3 Mtx34_GetAxisZ(const Mtx34 *self);
f32 Vec3_Dot(VEC3 a, VEC3 b);
VEC3 Vec3_Normalize(VEC3 v);
AIArea *CardInfo_GetShot(void *self, s32 shot);
CardRecord *CardInfo_GetCard(void *self, s32 card);
MonsterRecord *CardInfo_GetMonster(void *self, s32 index);
s32 AIPriority_IsInArea(const AIArea *self, const VEC3 *pos, const VEC3 *dir, const VEC3 *point);
s32 Racer_CanBeTargeted(RacerView *self);
RacerDuelView *Racer_GetDuel(RacerView *self);
s32 RacerDuel_HasFieldMonster(RacerDuelView *self);
s32 RacerDuel_GetHandCard(RacerDuelView *self, s32 index);
s16 RaceMonster_GetCardLevel(void *self);
ActiveShot *RaceManager_GetActiveShot(void *self, s32 index);
}
struct CBezier : Bezier {
    CBezier() { Bezier_ctor(this); }
    ~CBezier() { dtor_8001EF50(this, -1); }
};
struct CMtx34 : Mtx34 {
    CMtx34() {}
    ~CMtx34() { Mtx34_dtor(this, -1); }
};
extern "C" {
CMtx34 Racer_GetMatrix36C(RacerView *self);
}

static inline RacerView *TargetAt(AITargets *targets, s32 i) { return targets->racers[i]; }
static inline void *CardInfo_Get() { return gCardInfo; }
extern "C" {
/* conditions on places and directions: 0 straight course ahead, 1 racers in a shot area, 2 a synchro monster in the own hand
   whose level fits the field monster of a target (value 0: no such card), 3 lying traps on the course */
s32 AIPriority_TestGeometry(AITestContext *context, const AITestCondition *condition, AITargets *targets) {
    void *monster;

    s32 outside;
    s32 isOutside;

    void *cardInfo;

    f32 minDotAhead;

    s32 slot;

    s32 shotNo;
    s32 hits = 0;

    switch (condition->kind) {
    case 0: {
        StagePathCurve *curve = context->curve;
        CBezier bezier;
        BezierPoints points;
        s32 segment = context->segment;
        f32 minDot = CosDeg(15.0f);
        f32 minDotAhead = CosDeg(10.0f);
        VEC3 dir;
        VEC3 tangent;
        VEC3 tangentAhead;

        dir = Mtx34_GetAxisZ(&Racer_GetMatrix36C(context->racer));
        dir.y = 0.0f;
        if (dir.LenSq() < 0.0001f) {
            dir.z = 1.0f;
            dir.x = dir.y = 0.0f;
        } else {
            dir = Vec3_Normalize(dir);
        }
        StagePathCurve_GetSegment(curve, &points, segment, 0);
        Bezier_SetPoints(&bezier, &points);
        tangent = Bezier_GetTangent(&bezier, context->segmentRate);
        if (tangent.LenSq() < 0.0001f) {
            tangent.x = tangent.y = 0.0f;
            tangent.z = 1.0f;
        } else {
            tangent = Vec3_Normalize(tangent);
        }
        if (Vec3_Dot(dir, tangent) >= minDot) {
            f32 length = context->segmentLength;
            f32 ahead = context->segmentPos + condition->comparator;

            while (ahead > length) {
                segment = StagePathCurve_AddSegment(curve, segment, 1);
                StagePathCurve_GetSegment(curve, &points, segment, 0);
                Bezier_SetPoints(&bezier, &points);
                ahead -= length;
                length = Bezier_GetLength(&bezier);
            }
            tangentAhead = Bezier_GetTangent(&bezier, Bezier_FindParamByLength(&bezier, ahead));
            if (tangentAhead.LenSq() < 0.0001f) {
                tangentAhead.x = tangentAhead.y = 0.0f;
                tangentAhead.z = 1.0f;
            } else {
                tangentAhead = Vec3_Normalize(tangentAhead);
            }
            if (Vec3_Dot(tangent, tangentAhead) >= minDotAhead) {
                return 1;
            }
        }
        break;
    }
    case 1: {
        AIArea *area = CardInfo_GetShot(gCardInfo, 27);
        RacerView *racer = context->racer;
        VEC3 pos = racer->pos;
        VEC3 dir = Mtx34_GetAxisZ(&Racer_GetMatrix36C(racer));

        if (targets->needed >= 0) {
            for (s32 i = 0; i < targets->count; i++) {
                outside = condition->comparator;

                if ((outside == 0) == (AIPriority_IsInArea(area, &pos, &dir, &targets->racers[i]->GetPos()) == 0) && (outside == 0 || Racer_CanBeTargeted(targets->racers[i]))) {
                    hits++;
                    if (targets->needed <= hits) {
                        return 1;
                    }
                }
            }
        } else {
            for (s32 k = 0; k < targets->count; k++) {
                isOutside = condition->comparator;

                if ((isOutside == 0) == (AIPriority_IsInArea(area, &pos, &dir, &targets->racers[k]->GetPos()) == 0) && (isOutside == 0 || Racer_CanBeTargeted(targets->racers[k]))) {
                    return 0;
                }
            }
            return 1;
        }
        break;
    }
    case 2: {
        RacerDuelView *duel = context->duel;
        cardInfo = CardInfo_Get();
        s32 handCount = duel->handCount;

        for (slot = 0; slot < targets->count; slot++) {
            if (RacerDuel_HasFieldMonster(Racer_GetDuel(targets->racers[slot]))) {
                monster = TargetAt(targets, slot)->GetMonster();
                s32 passed = condition->value == 0;

                for (s32 j = 0; j < handCount; j++) {
                    CardRecord *card = CardInfo_GetCard(cardInfo, RacerDuel_GetHandCard(duel, j));

                    if (card->kind == 0) {
                        MonsterRecord *record = CardInfo_GetMonster(cardInfo, card->index);

                        if (record->kind == 3 && sAIComparators[condition->comparator](record->level, RaceMonster_GetCardLevel(monster))) {
                            passed = passed == 0;
                            break;
                        }
                    }
                }
                if (passed) {
                    hits++;
                    if (targets->needed <= hits) {
                        return 1;
                    }
                }
            }
        }
        break;
    }
    case 3:
        for (shotNo = 0; shotNo < 50; shotNo++) {
            ActiveShot *shot = RaceManager_GetActiveShot(context->raceManager, shotNo);

            if (shot != NULL && shot->GetState().number >= 32 && shot->GetState().number < 90 && shot->GetVelocity().LenSq() < 0.0001f) {
                hits++;
                if (condition->value <= hits) {
                    return 1;
                }
            }
        }
        break;
    }
    return 0;
}
}
#pragma cplusplus reset
