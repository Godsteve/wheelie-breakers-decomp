/* game/engine/race_racer_duel__80033FF4.c: RacerDuel_OnAttackHit. Belongs to game/engine/race_racer_duel.c, kept apart because its declarations differ from its neighbours'. */
/* 80033FF4 size 0x85C proven: damage to monster or life points, traps */
#include "wb/engine.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/vec_r3a.h"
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

struct HitDuel;
struct HitRacer;
struct HitEffectInfo;
struct MonsterInfo;
struct RacerEffect;
struct RaceVoice;
struct CardRecord {
    u16 number;
    u16 kind; /* 0 monster, 1 magic, 2 trap */
    u16 index;
};
struct ShotDamage {
    s16 attack;
    s16 unk2;
    s16 card;
    s16 power;
    u32 serial; /* 0x08: the same for all shots of one attack */
};
struct HitResource {
    u8 unk0[0x548];
    MonsterInfo *monsterInfo; /* 0x548 */
};
struct CardMotion {
    u8 unk0[0x74];
    f32 scale; /* 0x74 */
};
struct HitMonster {
    u8 unk0[0x13C];
    f32 effectScale; /* 0x13C */
    u8 unk140[0x5C];
    s16 defense; /* 0x19C */
    u8 unk19E[0x12];
    s16 lastDamage; /* 0x1B0 */
};
struct HitRaceManager {
    u8 unk0[0xEC];
    s32 humanCount; /* 0xEC */
    u8 unkF0[0xC];
    u8 replayMode; /* 0xFC */
    u8 unkFD[0x31B];
    u8 voiceEnabled; /* 0x418 */
};
struct HitRacer {
    u8 unk0[0x2C];
    s32 index;  /* 0x2C */
    u8 isHuman; /* 0x30 */
    u8 unk31[0x29F];
    f32 effectScale; /* 0x2D0 */
    u8 unk2D4[0x34];
    f32 heading; /* 0x308 */
    u8 unk30C[0x120];
    VEC3 pos; /* 0x42C */
    u8 unk438[0x130];
    u8 soundEnabled; /* 0x568 */
    u8 unk569[0x3F];
    s16 finishState; /* 0x5A8 */
};
struct HitCardEffect {
    s16 type;
    s16 unk2;
    s16 unk4;
    s16 time; /* 0x06, -4 = until the next hit */
    s32 unk8;
};
struct HitDuel {
    HitResource *resource; /* 0x00 */
    RaceVoice *voice;      /* 0x04 */
    HitRacer *racer;       /* 0x08 */
    HitMonster *monster;   /* 0x0C */
    HitRaceManager *raceManager; /* 0x10 */
    u8 unk14[0x4];
    RacerEffect *hitEffect;      /* 0x18 */
    CardMotion *magicEffects[2]; /* 0x1C */
    u8 unk24[0xFE];
    s16 lifePoints; /* 0x122 */
    u8 unk124[0xA];
    u8 hudEnabled; /* 0x12E */
    u8 unk12F;
    u32 flags;      /* 0x130 */
    s16 racerIndex; /* 0x134 */
    u8 unk136[0xE];
    HitCardEffect effects[20]; /* 0x144 */
    s16 lastTrap;              /* 0x234 */
    u8 unk236[0xE];
    s16 fieldMonster; /* 0x244 */
    u8 unk246[0x1A];
    u32 blockedSerial; /* 0x260: attack whose other shots are blocked too */
    u8 unk264[0x22];
    s16 magicHit;      /* 0x286: 1 racer hit, 2 monster hit */
    s16 monsterResult; /* 0x288 */
    u8 unk28A[0x62];
    u8 hitEffectActive;    /* 0x2EC */
    u8 hitEffectOnMonster; /* 0x2ED */
    u8 unk2EE[0x2];
    f32 hitEffectAngle; /* 0x2F0 */
    u8 magicActive;     /* 0x2F4 */
    u8 magicOnMonster;  /* 0x2F5 */
    u8 trapActive;      /* 0x2F6 */
    u8 trapOnMonster;   /* 0x2F7 */
    u8 unk2F8[0xF8];
    s32 showMessages[4]; /* 0x3F0, -1 free */
    s32 hideMessages[4]; /* 0x400 */
    u8 unk410[0x4];
    s32 activationType;    /* 0x414 */
    s32 activationTimer;   /* 0x418 */
    ShotDamage *eventData; /* 0x41C */
    s16 eventValue;        /* 0x420 */
    u8 unk422[0x1A];
    s32 statDamage;         /* 0x43C */
    s32 statRacersDowned;   /* 0x440 */
    s32 statMonstersKilled; /* 0x444 */
    s32 comboTimer;         /* 0x448, counts after a monster was destroyed */
    s16 comboRacer;         /* 0x44C */
    u8 unk44E[0xA];
    s32 talkState; /* 0x458 */
    u8 unk45C[0xC];
    s32 talkPriority; /* 0x468 */
    s32 talkRacer;    /* 0x46C */
    s32 talkVoice;    /* 0x470 */
};
extern void *gCardInfo;
CardRecord *CardInfo_GetCard(void *cardInfo, s16 card);
HitDuel *Racer_GetDuel(HitRacer *racer);
s32 Racer_GetRank(HitRacer *racer);
void Racer_CheckTraps(HitRacer *racer, s16 trigger, s16 value, s16 racerNo);
void Racer_TriggerMonsterEffect(HitRacer *racer, s16 trigger, s16 value, s16 racerNo);
void Racer_TriggerMonsterEffectEx(HitRacer *racer, s16 card, s16 trigger, s16 value, s16 racerNo);
void Racer_StartTimer520(HitRacer *racer);
void Racer_StartSpin(HitRacer *racer);
void Racer_ApplySlowdown(HitRacer *racer, s32 damage);
void Racer_ResetTimer5A4(HitRacer *racer);
void RacerDuel_ApplyMagic(HitDuel *self, HitRacer *source, s16 card);
void RacerDuel_CheckTraps(HitDuel *self, s16 trigger, s16 value, s16 racerNo);
void RacerDuel_AddLifePoints(HitDuel *self, s16 amount);
void RacerDuel_RemoveEffect(HitDuel *self, s32 slot);
void RaceMonster_ApplyCardEffects(HitMonster *self, s32 trigger, s32 value, s32 racerNo);
s32 RaceMonster_ApplyDamage(HitMonster *self, s16 damage);
s32 RaceMonster_IsDestroyPending(HitMonster *self);
HitEffectInfo *RaceResource_GetEffectListEntry(HitResource *self, s16 index);
void RacerEffect_Stop(RacerEffect *self);
void RacerEffect_SetInfo(RacerEffect *self, HitEffectInfo *info);
void RacerEffect_Start(RacerEffect *self);
void *MonsterInfo_FindRacerEffect(MonsterInfo *self, s16 id);
void CRaceCardMotion_Stop(CardMotion *self);
void CRaceCardMotion_SetParam(CardMotion *self, void *param);
void CRaceCardMotion_Start(CardMotion *self);
void RaceVoice_Request(RaceVoice *self, s16 racerNo, s16 voice, u8 front);
void RaceManager_RequestNavi(HitRaceManager *self, s16 line, s16 variant, s16 unk3);
void RaceManager_SetHudStatusFlag14C(HitRaceManager *self, s16 racerIndex, s32 flag);
void RaceManager_SetHudStatusFlag16C(HitRaceManager *self, s16 racerIndex, s32 flag);
f32 Atan2FIdx__Q24nw4r4mathFff(f32 y, f32 x);

static inline f32 Atan2Rad(f32 y, f32 x) {
    return 0.024543693f * Atan2FIdx__Q24nw4r4mathFff(y, x);
}

static inline VEC3 Racer_GetPos(const HitRacer *racer) {
    return racer->pos;
}

static inline f32 GetMonsterScale(const HitMonster *monster) {
    return monster->effectScale;
}

static inline f32 GetRacerScale(const HitRacer *racer) {
    return racer->effectScale;
}

static inline f32 GetHeading(const HitRacer *racer) {
    return racer->heading;
}

static inline void NotifyHit(HitDuel *self, s32 trigger, s16 attackerNo) {
    RacerDuel_CheckTraps(self, trigger, 1, attackerNo);
    if (self->racer->finishState == 0 && self->fieldMonster >= 0) {
        RaceMonster_ApplyCardEffects(self->monster, trigger, 1, attackerNo);
    }
}

static inline void StartTrapEffect(HitDuel *self) {
    void *param = MonsterInfo_FindRacerEffect(self->resource->monsterInfo, self->lastTrap);

    if (param != NULL) {
        f32 scale;

        CRaceCardMotion_Stop(self->magicEffects[1]);
        CRaceCardMotion_SetParam(self->magicEffects[1], param);
        CRaceCardMotion_Start(self->magicEffects[1]);
        if (self->fieldMonster >= 0) {
            scale = 5.0f * GetMonsterScale(self->monster);
            self->trapOnMonster = 1;
        } else {
            scale = 5.0f * GetRacerScale(self->racer);
            self->trapOnMonster = 0;
        }
        self->magicEffects[1]->scale = scale;
        self->trapActive = 1;
    }
}

static inline void ShowMessage(HitDuel *self, s32 message) {
    for (s32 i = 0; i < 4; i++) {
        if (self->showMessages[i] == -1) {
            self->showMessages[i] = message;
            break;
        }
    }
}

/* effects that last until the next hit */
static inline void RemoveHitEffects(HitDuel *self) {
    for (s32 i = 0; i < 20; i++) {
        if (self->effects[i].type != 0 && self->effects[i].time == -4) {
            RacerDuel_RemoveEffect(self, i);
        }
    }
}

static inline void RequestTalk(HitDuel *self, s32 priority, s16 racerNo, s32 voice) {
    if (self->talkState != 2 && self->talkPriority < priority) {
        self->talkRacer = racerNo;
        self->talkPriority = priority;
        self->talkVoice = voice;
    }
}

static inline s32 GetHitVoice(HitDuel *self) {
    if (self->fieldMonster >= 0) {
        if (self->monster->defense <= 0) {
            return 13;
        }
        return 11;
    }
    if (self->lifePoints <= 0) {
        return 12;
    }
    return 10;
}

/* a shot of another racer hits: the damage goes to the monster on the field or to the life points */
void RacerDuel_OnAttackHit(HitDuel *self, HitRacer *attacker, ShotDamage *damage, const VEC3 *pos, const VEC3 *velocity) {
    CardRecord *card = CardInfo_GetCard(gCardInfo, damage->card);
    if (card == NULL) {
        return;
    }
    if (card->kind == 1) {
        RacerDuel_ApplyMagic(self, attacker, damage->card);
        return;
    }
    if (card->kind == 2) {
        return;
    }
    s16 attackerNo = attacker->index;
    s16 ownNo = self->racer->index;
    self->eventData = damage;
    self->magicHit = 0;
    HitDuel *attackerDuel = Racer_GetDuel(attacker);
    attackerDuel->magicHit = 0;
    NotifyHit(self, 2, attackerNo);
    Racer_CheckTraps(attacker, 2, 0, ownNo);
    Racer_TriggerMonsterEffect(attacker, 2, 0, ownNo);

    VEC3 direction(-velocity->x, 0.0f, -velocity->z);
    if (0.0f == Vec3_Length(direction)) {
        direction = *pos - Racer_GetPos(self->racer);
        direction.y = 0.0f;
    }
    direction = Vec3_Normalize(direction);
    self->hitEffectAngle = Atan2Rad(direction.x, direction.z) - GetHeading(self->racer);

    s32 blocked = 0;
    if (self->blockedSerial != 0xFFFFFFFF && self->blockedSerial == damage->serial) {
        blocked = 1;
    }
    self->eventValue = 0;
    if (self->flags & 0x2000000) {
        HitEffectInfo *hitEffect = RaceResource_GetEffectListEntry(self->resource, damage->power);
        if (hitEffect != NULL) {
            RacerEffect_Stop(self->hitEffect);
            RacerEffect_SetInfo(self->hitEffect, hitEffect);
            RacerEffect_Start(self->hitEffect);
            self->hitEffectActive = 1;
        }
        self->blockedSerial = 0xFFFFFFFF;
    } else if ((self->flags & 0x100000) || blocked) {
        if (self->lastTrap > 0) {
            StartTrapEffect(self);
            HitEffectInfo *hitEffect = RaceResource_GetEffectListEntry(self->resource, damage->power);
            if (hitEffect != NULL) {
                RacerEffect_Stop(self->hitEffect);
                RacerEffect_SetInfo(self->hitEffect, hitEffect);
                RacerEffect_Start(self->hitEffect);
                self->hitEffectActive = 1;
            }
            if (self->fieldMonster >= 0) {
                self->hitEffectOnMonster = 1;
            } else {
                self->hitEffectOnMonster = 0;
            }
        }
        self->blockedSerial = damage->serial;
    } else {
        s32 slowdown;
        s16 defense = self->monster->defense;
        if (self->fieldMonster >= 0 && defense > 0) {
            slowdown = RaceMonster_ApplyDamage(self->monster, damage->attack);
            self->hitEffectOnMonster = 1;
            self->eventValue = -self->monster->lastDamage;
            if (self->monster->defense <= 0) {
                HitDuel *killer = Racer_GetDuel(attacker);
                s16 racerNo = self->racer->index;
                killer->statMonstersKilled++;
                if (killer->raceManager->voiceEnabled && killer->racer->soundEnabled) {
                    RaceVoice_Request(killer->voice, killer->racerIndex, 14, 0);
                }
                killer->comboRacer = racerNo;
                if (Racer_GetRank(killer->racer) == 0) {
                    killer->comboTimer = 0;
                }
                Racer_StartTimer520(killer->racer);
                self->monsterResult = 1;
            }
            RaceManager_SetHudStatusFlag16C(self->raceManager, self->racerIndex, 1);
            self->magicHit = 2;
            attackerDuel->magicHit = 2;
        } else {
            RacerDuel_AddLifePoints(self, -damage->attack);
            slowdown = damage->attack;
            self->hitEffectOnMonster = 0;
            self->eventValue = damage->attack;
            if (self->lifePoints <= 0) {
                Racer_StartSpin(self->racer);
                slowdown = 0;
            }
            ShowMessage(self, 0);
            RaceManager_SetHudStatusFlag14C(self->raceManager, self->racerIndex, 1);
            self->magicHit = 1;
            attackerDuel->magicHit = 1;
        }
        if (slowdown > 0) {
            Racer_ApplySlowdown(self->racer, slowdown);
        }
        self->activationType = 2;
        self->activationTimer = 120;
        HitEffectInfo *hitEffect = RaceResource_GetEffectListEntry(self->resource, damage->power);
        if (hitEffect != NULL) {
            RacerEffect_Stop(self->hitEffect);
            RacerEffect_SetInfo(self->hitEffect, hitEffect);
            RacerEffect_Start(self->hitEffect);
            self->hitEffectActive = 1;
        }
        HitDuel *duel = Racer_GetDuel(attacker);
        duel->activationType = 1;
        duel->activationTimer = 120;
        self->blockedSerial = 0xFFFFFFFF;
        if (self->eventValue > 0) {
            Racer_TriggerMonsterEffectEx(attacker, damage->card, 3, 0, ownNo);
            NotifyHit(self, 3, attackerNo);
            Racer_CheckTraps(attacker, 3, 0, ownNo);
        }
    }
    if (RaceMonster_IsDestroyPending(self->monster)) {
        Racer_TriggerMonsterEffect(attacker, 9, 1, ownNo);
    }
    if (self->hudEnabled) {
        RequestTalk(self, 1, attackerNo, 19);
    } else if (self->eventValue > 0) {
        if (attacker->isHuman && self->raceManager->humanCount <= 2 && !self->raceManager->replayMode) {
            HitDuel *duel = Racer_GetDuel(attacker);
            s32 voice;
            if (self->fieldMonster >= 0) {
                if (self->monster->defense <= 0) {
                    voice = 13;
                } else {
                    voice = 11;
                }
            } else if (self->lifePoints <= 0) {
                voice = 12;
            } else {
                voice = 10;
            }
            RequestTalk(duel, 2, self->racerIndex, voice);
        } else {
            RaceVoice_Request(self->voice, self->racerIndex, GetHitVoice(self), 0);
        }
    }
    RemoveHitEffects(self);
    HitDuel *duel = Racer_GetDuel(attacker);
    duel->statDamage += self->eventValue;
    if (self->lifePoints <= 0) {
        s16 racerNo = self->racer->index;
        duel->statRacersDowned++;
        if (Racer_GetRank(duel->racer) == 0 && racerNo == duel->comboRacer && duel->comboTimer < 300) {
            RaceManager_RequestNavi(duel->raceManager, 16, 1, 0);
            duel->comboTimer = -1;
            duel->comboRacer = -1;
        }
        Racer_StartTimer520(duel->racer);
    }
    self->eventData = NULL;
    Racer_ResetTimer5A4(self->racer);
    self->magicHit = 0;
    attackerDuel->magicHit = 0;
}
}
#pragma cplusplus reset
