/* game/race2/race_shot__8009A460.c: Shot_Create. Belongs to game/race2/race_shot.c, kept apart because its declarations differ from its neighbours'. */
/* 8009A460 size 0x4D0 proven: CardInfo_GetShot, builds model/effect, state active */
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
/* nw4r::g3d::ResMdl: one model of a resource file */
struct ResMdlData {
    u8 unk0[0x48];
    s32 toName; /* 0x48 relative to the model */
};
extern CardInfo *gCardInfo;
extern void *gSoundManager;
extern const f32 lbl_803B2FA8; /* default volume */
extern const char lbl_80267BC0[]; /* "%s::%s: Object not valid." */
extern const char lbl_80267BE0[]; /* "g3d_resmdl_ac.h" */
extern const char lbl_803B11A4[7]; /* "ResMdl" */
extern const char lbl_803B12B0[4]; /* "ref" */
extern const char lbl_80254220[]; /* "Eff", "Card" */
void Panic__Q24nw4r2dbFPCciPCce(const char *file, int line, const char *format, ...);
s32 strcmp(const char *a, const char *b);
u32 strlen(const char *text);
void *memcpy(void *dst, const void *src, u32 size);
void *operator_new(u32 size, s32 heap);
void *operator_new_array(u32 size, s32 heap);
void *G3dResource_ctor(void *res, void *data);
s32 G3dResource_GetResMdlNumEntries(void *res);
ResMdlData *G3dResource_GetResMdlByIndex(void *res, s32 index);
void *Model_ctorRes(void *model, void *res, s32 index);
void Model_BindAllTextures(void *model, void *texture);
ShotRec *CardInfo_GetShot(CardInfo *self, s32 shotNo);
void *RaceResource_GetMonsterModel(void *self, s32 monster, s32 kind);
s32 RaceResource_GetMonsterModelSize(void *self, s32 monster, s32 kind);
void *RaceResource_GetMonsterTexture(void *self, s32 monster, s32 kind);
s32 Stage_CheckHit(Stage *self, HitRay *ray);
void SoundManager_Play3D(void *self, s32 soundId, VEC3 *pos, s32 *handle, s32 front, s32 speaker, s32 player, f32 volume, f32 pitch);
void SoundManager_SetFxSend(void *self, s32 *handle, s32 on);
void Shot_SetupVisual(ShotV *self, s32 phase);
void Shot_Release(ShotV *self);
void Shot_InitCourseFollow(ShotV *self);

inline const char *GetModelName(void *res, s32 index) {
    ResMdlData *mdl = G3dResource_GetResMdlByIndex(res, index);

    if (mdl == NULL) {
        Panic__Q24nw4r2dbFPCciPCce(lbl_80267BE0, 0x72, lbl_80267BC0, lbl_803B11A4, lbl_803B12B0);
    }
    if (mdl->toName != 0) {
        return (const char *)mdl + mdl->toName;
    }
    return NULL;
}

/* Starts a shot of the given kind; owner, target, position and direction were set before. */
void Shot_Create(ShotV *self, s16 shotNo) {
    Shot_Release(self);
    self->record = CardInfo_GetShot(gCardInfo, shotNo);
    if (self->record == NULL) {
        return;
    }
    self->dt = 1.0f / 60.0f;
    if (self->record->moveType == 3) {
        void *file = RaceResource_GetMonsterModel(self->files, self->record->modelIndex[0], 0);
        s32 size = RaceResource_GetMonsterModelSize(self->files, self->record->modelIndex[0], 0);
        self->buf = operator_new_array(size, 1);
        memcpy(self->buf, file, size);
        void *res = operator_new(4, 1);
        if (res != NULL) {
            res = G3dResource_ctor(res, self->buf);
        }
        self->res = res;
        s32 count = G3dResource_GetResMdlNumEntries(self->res);
        s32 modelNo = -1;
        for (s32 i = 0; i < count; i++) {
            const char *name = GetModelName(self->res, i);
            s32 isExtra = 0;
            s32 end = strlen(name) - 3; if (strcmp(name + end, lbl_80254220) == 0) {
                isExtra = 1;
            }
            end = strlen(name) - 4; if (strcmp(name + end, lbl_80254220 + 4) == 0) {
                isExtra = 1;
            }
            if (!isExtra) {
                modelNo = i;
                break;
            }
        }
        void *model = operator_new(0x34, 1);
        if (model != NULL) {
            model = Model_ctorRes(model, self->res, modelNo);
        }
        self->model = model;
        Model_BindAllTextures(self->model, RaceResource_GetMonsterTexture(self->files, self->record->modelIndex[0], 0));
        self->up = VEC3(0.0f, 1.0f, 0.0f);
        self->vel = VEC3(0.0f, -9.0f, 0.0f);
        self->modelScale = VEC3(0.1f, 0.1f, 0.1f);
        self->effectScaleBase = 0.1f;
        self->effectScale = VEC3(0.1f, 0.1f, 0.1f);
        self->boxHalf = VEC3(1.0f, 1.0f, 0.5f);
    } else {
        self->vel *= self->record->flySpeed;
        Shot_SetupVisual(self, 0);
    }
    self->lifetime = self->record->lifetime;
    self->followsCourse = 1;
    self->courseDir = 0;
    self->pathIndex = 0;
    self->pathT = 0.0f;
    self->pathDist = 0.0f;
    self->pathLength = 0.0f;
    self->unkC4 = 0;
    self->turnWait = 0;
    self->hitRadius = self->record->hitRadius;
    self->state = 2;
    if (self->record->moveType == 1 || self->record->moveType == 2 || self->record->moveType == 4 || (self->record->flags & 1)) {
        self->state |= 0x10;
    }
    switch (self->record->moveType) {
    case 0:
    case 2:
    case 5:
        Shot_InitCourseFollow(self);
        break;
    }
    HitRay ray;
    ray.start = self->pos * 10.0f;
    ray.end = self->pos * 10.0f;
    ray.end.y -= 500.0f;
    ray.kind = 2;
    ray.unk1C = 0;
    ray.unk44 = 0;
    s32 isInTunnel = 0;
    if (Stage_CheckHit(self->course, &ray)) {
        self->groundHeight = self->pos.y - 0.1f * ray.hitPos.y;
        if (ray.attr & 0x100) {
            isInTunnel = 1;
        }
    } else {
        self->groundHeight = 1.0f;
    }
    self->unk120 = -1;
    self->boxHit = -1;
    self->phase = 0;
    self->hitCount = 0;
    if (self->record->loopSeId > 0 && self->race->soundOn) {
        self->seHandle = 0;
        SoundManager_Play3D(gSoundManager, self->record->loopSeId, &self->pos, &self->seHandle, 0, 0, 0, lbl_803B2FA8, 1.0f);
        if (isInTunnel) {
            SoundManager_SetFxSend(gSoundManager, &self->seHandle, 1);
        } else {
            SoundManager_SetFxSend(gSoundManager, &self->seHandle, 0);
        }
        self->state |= 0x100;
    } else {
        self->seHandle = 0;
        self->state &= ~0x100;
    }
}
}
#pragma cplusplus reset
