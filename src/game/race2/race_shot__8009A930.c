/* game/race2/race_shot__8009A930.c: Shot_Update. Belongs to game/race2/race_shot.c, kept apart because its declarations differ from its neighbours'. */
/* 8009A930 size 0x708 proven: moves by type, wall/ground hit, lifetime, SE */
#include "wb/race2.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#define WB_VEC3_REVERSED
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
extern const f32 lbl_803B2FA8; /* default volume */
f32 Vec3_Length(VEC3 v);
VEC3 Vec3_Normalize(VEC3 v);
void Mtx34_SetTrans(Mtx34 *mtx, const VEC3 *trans);
void Mtx34_RotateY(Mtx34 *mtx, f32 angle);
s32 Stage_CheckHit(Stage *self, HitRay *ray);
void SoundManager_Play3D(void *self, s32 soundId, VEC3 *pos, s32 *handle, s32 front, s32 speaker, s32 player, f32 volume, f32 pitch);
void SoundManager_SetFxSend(void *self, s32 *handle, s32 on);
void SoundManager_Stop(void *self, s32 *handle, s32 fadeFrames);
s32 SoundManager_IsPlaying(void *self, s32 *handle);
void SoundManager_SetPosition(void *self, s32 *handle, VEC3 *pos);
void Shot_SetupVisual(ShotV *self, s32 phase);
void Shot_Release(ShotV *self);
void Shot_HomeToTarget(ShotV *self);
void Shot_HomeAlongCourse(ShotV *self);

/* Moves the shot by one frame: homing, wall and ground hits, landing, loop sound. */
void Shot_Update(ShotV *self) {
    if (self->state & 1) {
        return;
    }
    if (self->boxHit > 0) {
        if (--self->boxHit <= 0) {
            Shot_Release(self);
            self->state = 1;
            self->record = NULL;
            return;
        }
    }
    s32 checkWall = 0;
    s32 checkGround = 0;
    s32 checkPath = 0;
    s32 isHit;
    HitRay wallRay;
    HitRay groundRay;
    HitRay pathRay;
    switch (self->record->moveType) {
    case 2:
        if (self->phase == 1) {
            break;
        }
    case 0:
    case 5:
        checkWall = 1;
        checkGround = 1;
        if (self->record->homingLevel > 0) {
            if (self->target != NULL) {
                Shot_HomeToTarget(self);
            } else if (self->followsCourse) {
                Shot_HomeAlongCourse(self);
            }
        }
        {
            VEC3 dir = self->vel;
            dir.y = 0.0f;
            if (Vec3_Length(dir) > 0.0f) {
                dir = Vec3_Normalize(dir);
                self->yaw = Atan2Rad(dir.x, dir.z);
            }
        }
        break;
    case 1:
        if (self->phase == 0) {
            checkPath = 1;
            self->vel.y -= 9.8f * self->dt;
        }
        break;
    case 3:
        checkPath = 1;
        break;
    }
    VEC3 oldPos = self->pos;
    self->pos += self->vel * self->dt;
    Mtx34_SetTrans(&self->mtx, &self->pos);
    self->drawMtx = self->mtx;
    Mtx34_RotateY(&self->drawMtx, self->yaw);
    if (--self->lifetime <= 0) {
        Shot_Release(self);
        self->state = 1;
        self->record = NULL;
        return;
    }
    if (checkWall) {
        wallRay.start = oldPos * 10.0f;
        wallRay.end = self->pos * 10.0f;
        wallRay.kind = 2;
        wallRay.unk1C = 0;
        wallRay.unk44 = 0;
        if (Stage_CheckHit(self->course, &wallRay)) {
            Shot_Release(self);
            self->record = NULL;
            self->state = 1;
            return;
        }
    }
    s32 isInTunnel = 0;
    if (checkGround) {
        groundRay.start = self->pos * 10.0f;
        groundRay.end = self->pos * 10.0f;
        groundRay.end.y -= 100.0f;
        groundRay.kind = 2;
        groundRay.unk1C = 0;
        groundRay.unk44 = 0;
        if (Stage_CheckHit(self->course, &groundRay)) {
            self->pos.y = 0.1f * groundRay.hitPos.y + self->groundHeight;
            if (groundRay.attr & 0x100) {
                isInTunnel = 1;
            }
        }
    } else {
        if (checkPath) {
            pathRay.start = oldPos * 10.0f;
            pathRay.end = self->pos * 10.0f;
            pathRay.kind = 2;
            pathRay.unk1C = 0;
            pathRay.unk44 = 0;
            isHit = Stage_CheckHit(self->course, &pathRay);
        }
        if (self->record->moveType == 3) {
            if (isHit) {
                self->pos = pathRay.hitPos * 0.1f;
                self->vel.y = 0.0f;
            }
        } else if (self->record->moveType == 1 && self->phase == 0 && isHit) {
            self->phase = 1;
            self->hitRadius = self->record->areaRadius;
            self->pos = pathRay.hitPos * 0.1f;
            if (self->seHandle != 0) {
                SoundManager_Stop(gSoundManager, &self->seHandle, 0);
                self->state &= ~0x100;
                self->seHandle = 0;
            }
            if (self->race->soundOn) {
                void *sound = gSoundManager;
                s32 handle;
                SoundManager_Play3D(sound, 0x468, &self->pos, &handle, 0, 0, 0, lbl_803B2FA8, 1.0f);
                SoundManager_SetFxSend(sound, &handle, 0);
            }
            Shot_SetupVisual(self, 1);
            self->lifetime = self->record->areaLifetime;
            self->phaseFrame = -1;
            self->vel = VEC3(0.0f, 0.0f, 0.0f);
        }
    }
    if (self->state & 0x100) {
        void *sound = gSoundManager;
        if (self->seHandle != 0 && !SoundManager_IsPlaying(sound, &self->seHandle)) {
            SoundManager_Stop(sound, &self->seHandle, 0);
            self->seHandle = 0;
        }
        if (self->seHandle == 0) {
            SoundManager_Play3D(sound, self->record->loopSeId, &self->pos, &self->seHandle, 0, 0, 0, lbl_803B2FA8, 1.0f);
        }
        if (self->seHandle != 0) {
            SoundManager_SetPosition(sound, &self->seHandle, &self->pos);
            if (isInTunnel) {
                SoundManager_SetFxSend(sound, &self->seHandle, 1);
            } else {
                SoundManager_SetFxSend(sound, &self->seHandle, 0);
            }
        }
    }
    self->phaseFrame++;
    self->state |= 0x10000;
}
}
#pragma cplusplus reset
