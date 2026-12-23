/* game/race2/race_shot__8009B1B4.c: Shot_CheckHit. Belongs to game/race2/race_shot.c, kept apart because its declarations differ from its neighbours'. */
/* 8009B1B4 size 0x3C0 proven: tests one racer by shot type, applies damage 80029FAC */
#include "wb/race2.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/vec_r3e.h"
extern "C" {
struct Stage;
struct RaceV {
    u8 unk0[0x418];
    u8 soundOn; /* 0x418 */
};
struct RacerView {
    u8 unk0[0x2C];
    s32 index; /* 0x2C */
    u8 unk30[0x3FC];
    VEC3 pos; /* 0x42C */
};
struct Mtx34 {
    Mtx34() {}
    f32 m[3][4];
};
/* ShotRecord of race2.h, corrected */
struct ShotRec {
    u8 unk0[4];
    s16 moveType; /* 0x4 0, 5 course or target; 1 thrown; 2 hit, then area; 3 box; 4 cone */
    s16 flags; /* 0x6 1 = goes on after a hit */
    s16 lifetime; /* 0x8 */
    s16 areaLifetime; /* 0xA */
    s16 areaHitFrame; /* 0xC */
    s16 homingLevel; /* 0xE index of the turn rate tables */
    s16 loopSeId; /* 0x10 */
    f32 flySpeed; /* 0x14 factor for the start velocity; 0 = stays in place */
    f32 hitRadius; /* 0x18 copied to Shot.speed (0xE4) */
    f32 areaRadius; /* 0x1C the same for the area phase */
    f32 coneAngle; /* 0x20 radians */
    f32 range; /* 0x24 */
    s16 modelIndex[2]; /* 0x28 per phase, -1 none */
    f32 modelScale[2]; /* 0x2C */
    s16 effectIndex[2]; /* 0x34 per phase, -1 none */
    f32 effectScale[2]; /* 0x38 */
    u8 unk40[4];
};
/* ray for Stage_CheckHit, in the ten times larger units of the stage data */
struct HitRay {
    VEC3 start; /* 0x0 */
    VEC3 end; /* 0xC */
    s32 kind; /* 0x18 */
    s32 unk1C; /* 0x1C */
    VEC3 hitPos; /* 0x20 */
    u8 unk2C[0x10];
    u32 attr; /* 0x3C of the triangle that was hit */
    u8 unk40[4];
    s32 unk44; /* 0x44 */
};
/* Shot of race2.h with VEC3 members */
struct ShotV {
    void *buf; /* 0x0 */
    void *res; /* 0x4 G3dResource */
    void *model; /* 0x8 */
    AnmSet *anmSet; /* 0xC */
    void *effect; /* 0x10 */
    ShotRec *record; /* 0x14 */
    VEC3 pos; /* 0x18 */
    VEC3 vel; /* 0x24 */
    Mtx34 mtx; /* 0x30 position only */
    Mtx34 drawMtx; /* 0x60 position and yaw */
    VEC3 modelScale; /* 0x90 */
    VEC3 effectScale; /* 0x9C */
    f32 effectScaleBase; /* 0xA8 */
    s32 lifetime; /* 0xAC */
    u8 followsCourse; /* 0xB0 */
    s8 courseDir; /* 0xB1 1 backward, 0 forward */
    u8 unkB2[2];
    s32 pathIndex; /* 0xB4 */
    f32 pathT; /* 0xB8 */
    f32 pathDist; /* 0xBC */
    f32 pathLength; /* 0xC0 */
    s32 unkC4; /* 0xC4 */
    s32 turnWait; /* 0xC8 */
    VEC3 boxHalf; /* 0xCC */
    VEC3 up; /* 0xD8 */
    f32 hitRadius; /* 0xE4 */
    f32 dt; /* 0xE8 1/60 */
    f32 yaw; /* 0xEC */
    s32 phase; /* 0xF0 0 flying, 1 area */
    s32 phaseFrame; /* 0xF4 */
    f32 groundHeight; /* 0xF8 */
    RacerView *owner; /* 0xFC */
    void *files; /* 0x100 RaceResource */
    Stage *course; /* 0x104 */
    RaceV *race; /* 0x108 */
    RacerView *target; /* 0x10C */
    u32 state; /* 0x110 1 free, 2 active, 0x10 pierces, 0x100 loop SE, 0x10000 drawable */
    s16 damage[4]; /* 0x114 */
    u32 damageFlags; /* 0x11C */
    s16 unk120; /* 0x120 */
    s16 boxHit; /* 0x122 -1 until the box test hit something */
    s16 hitCount; /* 0x124 */
    s16 hitRacer[8]; /* 0x126 */
    u8 unk136[2];
    s32 seHandle; /* 0x138 */
    u8 canHitOwner; /* 0x13C */
};
extern void *gSoundManager;
extern s16 lbl_803B12B4;
void Racer_OnAttackHit(RacerView *self, RacerView *attacker, s16 *damage, VEC3 *pos, VEC3 *vel);
s32 Racer_IsPointInBox(RacerView *self, VEC3 point, f32 margin);
void SoundManager_Stop(void *manager, s32 *handle, s32 fadeFrames);
void Shot_SetupVisual(ShotV *self, s32 phase);
void Shot_Release(ShotV *self);
void Shot_CheckBoxHit(ShotV *self, RacerView *racer);
s32 Shot_IsInCone(ShotV *self, RacerView *racer);

/* Tests the shot against one racer and applies the hit. Returns 1 if the racer was hit (never for a cone shot). */
s32 Shot_CheckHit(ShotV *self, RacerView *racer) {
    if (self->state & 1) {
        return 0;
    }
    if (self->record->moveType == 3) {
        if (self->boxHit == lbl_803B12B4) {
            return 0;
        }
        if (self->canHitOwner == 0 && self->owner == racer) {
            return 0;
        }
        Shot_CheckBoxHit(self, racer);
        s32 isHit = 0;
        if (self->boxHit == lbl_803B12B4) {
            Racer_OnAttackHit(racer, self->owner, self->damage, &self->pos, &self->vel);
            isHit = 1;
        }
        return isHit;
    }
    f32 radius = self->hitRadius;
    if (self->record->moveType == 1) {
        if (self->phase == 0) {
            return 0;
        }
        if (self->phaseFrame < self->record->areaHitFrame / 2 || self->phaseFrame > self->record->areaHitFrame) {
            return 0;
        }
        f32 ratio = (self->phaseFrame - self->record->areaHitFrame / 2.0f) / (self->record->areaHitFrame / 2.0f); radius = radius / 2.0f + ratio * (radius / 2.0f);
    } else if (self->record->moveType == 2 && self->phase == 1 && self->phaseFrame != self->record->areaHitFrame) {
        return 0;
    }
    if (self->canHitOwner == 0 && self->owner == racer) {
        return 0;
    }
    s16 racerIndex = racer->index;
    for (s32 i = 0; i < self->hitCount; i++) {
        if (racerIndex == self->hitRacer[i]) {
            return 0;
        }
    }
    if (self->record->moveType == 4) {
        if (Shot_IsInCone(self, racer)) {
            Racer_OnAttackHit(racer, self->owner, self->damage, &self->pos, &self->vel);
            if (self->hitCount < 8) {
                self->hitRacer[self->hitCount++] = racerIndex;
            }
        }
    } else if (Racer_IsPointInBox(racer, self->pos, radius)) {
        Racer_OnAttackHit(racer, self->owner, self->damage, &self->pos, &self->vel);
        if (self->record->moveType == 2 && self->phase == 0) {
            self->phase = 1;
            self->hitRadius = self->record->areaRadius;
            self->pos = VEC3(racer->pos);
            if (self->seHandle != 0) {
                SoundManager_Stop(gSoundManager, &self->seHandle, 0);
                self->state &= ~0x100;
                self->seHandle = 0;
            }
            Shot_SetupVisual(self, 1);
            self->lifetime = self->record->areaLifetime;
            self->phaseFrame = 0;
            self->vel = VEC3(0.0f, 0.0f, 0.0f);
        }
        if (self->state & 0x10) {
            if (self->hitCount < 8) {
                self->hitRacer[self->hitCount++] = racerIndex;
            }
        } else {
            Shot_Release(self);
            self->state = 1;
            self->record = NULL;
        }
        return 1;
    }
    return 0;
}
}
#pragma cplusplus reset
