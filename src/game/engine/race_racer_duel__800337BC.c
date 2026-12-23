/* game/engine/race_racer_duel__800337BC.c: RacerDuel_MonsterAttack. Belongs to game/engine/race_racer_duel.c, kept apart because its declarations differ from its neighbours'. */
/* 800337BC size 0x770 proven: creates the attack projectile and pays cost */
#include "wb/engine.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#define WB_VEC3_REVERSED
#include "wb/vec_r3b.h"
extern "C" {
f32 Vec3_Length(VEC3 v);
f32 Vec3_Dot(VEC3 a, VEC3 b);
VEC3 Vec3_Normalize(VEC3 v);
VEC3 Vec3_Cross(VEC3 a, VEC3 b);
VEC3 Mtx34_GetAxisX(const MTX34 *mtx);
VEC3 Mtx34_GetAxisY(const MTX34 *mtx);
VEC3 Mtx34_GetAxisZ(const MTX34 *mtx);
void Mtx34_SetTransColumn(MTX34 *mtx, const VEC3 *trans);
void Mtx34_dtor(MTX34 *mtx, s16 inCharge);
void Mtx34_FromQuat(MTX34 *out, const QUAT *quat);
void Quat_ctor(QUAT *self);
void Quat_Mult(QUAT *out, const QUAT *a, const QUAT *b);
void Quat_Scale(QUAT *self, f32 scale);
void Quat_Set(QUAT *self, f32 x, f32 y, f32 z, f32 w);
void dtor_8001EDEC(QUAT *self, s16 inCharge); /* Quat_dtor */

struct HitGroup;
struct Shot;
struct ShotDamage {
    s16 attack;
    s16 unk2;
    s16 card;
    s16 power;
    s32 serial;
};
struct ShotRecord {
    u8 unk0[0x4];
    s16 type; /* 0x04: 1 thrown at the target, 3 starts behind the bike */
    u8 unk6[0xE];
    f32 speed; /* 0x14 */
    u8 unk18[0x8];
    f32 aimAngle;    /* 0x20 */
    f32 aimDistance; /* 0x24 */
    u8 unk28[0x18];
    s16 power; /* 0x40 */
};
struct MonsterRecord {
    u8 unk0[0x16];
    s16 shotDivisor; /* 0x16 */
    s16 attackKind;  /* 0x18: 4 = three shots side by side */
};
struct AttackMonster {
    u8 unk0[0x1A4];
    s32 attack; /* 0x1A4 */
    u8 unk1A8[0x4];
    s32 unk1AC; /* 0x1AC */
};
struct AttackRacer {
    u8 unk0[0x2C];
    s32 index; /* 0x2C */
    u8 unk30[0x3FC];
    VEC3 pos;      /* 0x42C */
    VEC3 velocity; /* 0x438 */
};
struct AttackStage {
    u8 unk0[0x430];
    HitGroup *hitGroup; /* 0x430 */
};
struct AttackEffect {
    s16 type;
    s16 unk2;
    s16 unk4;
    s16 time; /* 0x06, -1 = until the next attack */
    s32 unk8;
};
struct AttackDuel {
    u8 unk0[0x8];
    AttackRacer *racer;       /* 0x08 */
    AttackMonster *monster;   /* 0x0C */
    RaceManager *raceManager; /* 0x10 */
    AttackStage *stage;       /* 0x14 */
    u8 unk18[0xC];
    Shot *lastShot;     /* 0x24 */
    Shot *previousShot; /* 0x28 */
    u8 unk2C[0x108];
    s16 racerIndex; /* 0x134 */
    u8 unk136[0xE];
    AttackEffect effects[20]; /* 0x144 */
    u8 unk234[0x10];
    s16 fieldMonster; /* 0x244 */
};
/* a line that is tested against the course */
struct HitRay {
    VEC3 start;       /* 0x00 */
    VEC3 end;         /* 0x0C */
    u32 mask;         /* 0x18 */
    s32 ownerId;      /* 0x1C */
    VEC3 hitPos;      /* 0x20 */
    VEC3 hitNormal;   /* 0x2C */
    f32 hitRate;      /* 0x38 */
    u32 hitAttr;      /* 0x3C */
    u8 hit;           /* 0x40 */
    void *lastVertex; /* 0x44 */

    void Set(const VEC3 &from, const VEC3 &to) {
        start = from;
        end = to;
        mask = 2;
        ownerId = 0;
        lastVertex = NULL;
    }
};
void Mtx34_ctor(MTX34 *self);
struct CMtx34 : MTX34 {
    CMtx34() { Mtx34_ctor(this); }
    ~CMtx34() { Mtx34_dtor(this, -1); }
};
extern void *gCardInfo;
VEC3 RaceMonster_GetFrontPosition(AttackMonster *self);
CMtx34 Racer_GetMtx(AttackRacer *self);
CMtx34 RaceMonster_GetMtx(AttackMonster *self);
VEC3 Mtx34_GetAxisX(const MTX34 *self);
VEC3 Mtx34_GetAxisZ(const MTX34 *self);
ShotRecord *CardInfo_GetShot(void *cardInfo, s32 index);
MonsterRecord *CardInfo_GetMonster(void *cardInfo, s32 index);
AttackRacer *RaceManager_FindRacerInCone(RaceManager *self, s16 racerNo, f32 angle, f32 maxDistance);
void HitGroup_CheckRays(HitGroup *self, s32 rayCount, HitRay *rays);
Shot *RaceManager_FindFreeShot(RaceManager *self);
void Shot_SetOwner(Shot *self, AttackRacer *owner);
void Shot_SetTarget(Shot *self, AttackRacer *target);
void Shot_Kill(Shot *self);
void Shot_SetPosVel(Shot *self, VEC3 pos, VEC3 velocity);
void Shot_SetDamageInfo(Shot *self, ShotDamage *damage);
void Shot_Create(Shot *self, s16 shotId);
VEC3 Racer_GetRearPos(AttackRacer *self);
void RacerDuel_RemoveEffect(AttackDuel *self, s32 slot);
void Racer_ResetTimer5A4(AttackRacer *racer);
void RaceManager_SetHudStatusFlag14C(RaceManager *manager, s16 racerIndex, s32 flag);

static inline void RemoveAttackEffects(AttackDuel *self) {
    for (s32 i = 0; i < 20; i++) {
        if (self->effects[i].type != 0 && self->effects[i].time == -1) {
            RacerDuel_RemoveEffect(self, i);
        }
    }
}

/* the monster on the field fires its shots at the racer in front of it */
void RacerDuel_MonsterAttack(AttackDuel *self, s32 attackSerial) {
    if (self->fieldMonster < 0) {
        return;
    }
    VEC3 pos = RaceMonster_GetFrontPosition(self->monster);
    VEC3 direction = Mtx34_GetAxisZ(&Racer_GetMtx(self->racer));
    ShotDamage damage;
    damage.attack = self->monster->attack;
    damage.unk2 = self->monster->unk1AC;
    damage.card = self->fieldMonster;
    damage.serial = attackSerial;
    ShotRecord *shotRecord = CardInfo_GetShot(gCardInfo, self->fieldMonster);
    MonsterRecord *monsterRecord = CardInfo_GetMonster(gCardInfo, self->fieldMonster);
    damage.attack = damage.attack / monsterRecord->shotDivisor;
    if (shotRecord == NULL) {
        return;
    }
    AttackRacer *target;
    s32 shotCount = 1;
    VEC3 offset(0.0f, 0.0f, 0.0f);
    VEC3 step(0.0f, 0.0f, 0.0f);
    if (monsterRecord->attackKind == 4) {
        shotCount = 3;
        CMtx34 monsterMtx = RaceMonster_GetMtx(self->monster);
        VEC3 side = Mtx34_GetAxisX(&monsterMtx);
        offset = side * -2.5f;
        step = side * 2.5f;
    }
    f32 aimAngle = shotRecord->aimAngle;
    f32 aimDistance = shotRecord->aimDistance;
    target = RaceManager_FindRacerInCone(self->raceManager, self->racer->index, aimAngle, aimDistance);
    if (target != NULL) {
        VEC3 targetPos = target->pos;
        VEC3 toTarget = targetPos - pos;
        VEC3 velocity = target->velocity;
        f32 distance = Vec3_Length(toTarget);
        if (shotRecord->speed > 0.0f) {
            f32 time = distance / shotRecord->speed;
            direction = targetPos + velocity * time - pos;
            direction.y = 0.0f;
            if (Vec3_Length(direction) < 0.01f) {
            } else {
                direction = Vec3_Normalize(direction);
            }
            if (shotRecord->type == 1) {
                /* height of the throw from the course at the place of the hit */
                HitRay rays[2];
                VEC3 hitArea = targetPos + velocity * (1.2f + time);
                rays[0].start = pos * 10.0f;
                rays[0].end = hitArea * 10.0f;
                rays[0].end.y = rays[0].start.y;
                rays[0].mask = 2;
                rays[0].ownerId = 0;
                rays[0].lastVertex = NULL;
                rays[1].start = hitArea * 10.0f + VEC3(0.0f, 100.0f, 0.0f);
                rays[1].end = hitArea * 10.0f - VEC3(0.0f, 1000.0f, 0.0f);
                rays[1].mask = 2;
                rays[1].ownerId = 0;
                rays[1].lastVertex = NULL;
                HitGroup_CheckRays(self->stage->hitGroup, 2, rays);
                if (rays[0].hit) {
                    direction.y = -0.01f;
                } else if (rays[1].hit) {
                    VEC3 hitPos = rays[1].hitPos * 0.1f;
                    VEC3 toHit = hitPos - pos;
                    toHit.y = 0.0f;
                    f32 hitTime = Vec3_Length(toHit) / shotRecord->speed;
                    direction.y = (4.9f * hitTime + (hitPos.y - pos.y) / hitTime) / shotRecord->speed;
                }
            }
        } else {
            direction = targetPos - pos;
            direction.y = 0.0f;
            if (Vec3_Length(direction) < 0.01f) {
            } else {
                direction = Vec3_Normalize(direction);
            }
        }
    }
    for (s32 i = 0; i < shotCount; i++) {
        Shot *shot = RaceManager_FindFreeShot(self->raceManager);
        if (shot == NULL) {
            break;
        }
        Shot_SetOwner(shot, self->racer);
        if (shotRecord->type == 3) {
            f32 height = pos.y;
            pos = Racer_GetRearPos(self->racer);
            pos.y = height;
            if (self->lastShot != NULL && self->previousShot != NULL) {
                Shot_Kill(self->previousShot);
                self->previousShot = NULL;
            }
        }
        Shot_SetTarget(shot, target);
        damage.power = shotRecord->power;
        VEC3 shotPos = pos + offset;
        Shot_SetPosVel(shot, shotPos, direction);
        Shot_SetDamageInfo(shot, &damage);
        Shot_Create(shot, self->fieldMonster);
        offset += step;
        if (self->lastShot != NULL) {
            self->previousShot = self->lastShot;
        }
        self->lastShot = shot;
    }
    RemoveAttackEffects(self);
    Racer_ResetTimer5A4(self->racer);
    RaceManager_SetHudStatusFlag14C(self->raceManager, self->racerIndex, 0x10);
}
}
#pragma cplusplus reset
