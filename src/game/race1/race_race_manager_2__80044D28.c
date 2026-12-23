/* game/race1/race_race_manager_2__80044D28.c: RaceManager_StartStartCamera. Belongs to game/race1/race_race_manager_2.c, kept apart because its declarations differ from its neighbours'. */
/* 80044D28 size 0x580 tested: prepares state 3, reads ResAnmScn | live: off: start camera state is not reached */
#include "wb/race1.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)

#include "wb/vec_r3b.h"
extern "C" {
f32 Vec3_Dot(VEC3 a, VEC3 b);
VEC3 Vec3_Normalize(VEC3 v);

struct SceneManager;
struct SceneLayer;
struct StageView;
struct RacerView;
struct ResAnmCamera;
/* nw4r::g3d::ResAnmScnData, the field used here */
struct ResAnmScnData {
    u8 unk0[0x34];
    u16 frameCount; /* 0x34 */
};
struct CameraAnmResult {
    u32 flags;
    s32 projType;
    VEC3 pos; /* 0x08 */
    f32 aspect;
    f32 nearZ;
    f32 farZ;
    VEC3 target; /* 0x20 */
    f32 twist;
    f32 fovy; /* 0x30 */
    f32 orthoHeight;
};
/* a line that is tested against the course */
struct CourseRay {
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

    CourseRay() {
        mask = 2;
        ownerId = 0;
        lastVertex = NULL;
    }
};
extern SceneManager *g_sceneManager;
extern s8 lbl_803B2D60[6];         /* riders with a model effect */
extern const s32 lbl_80244B18[];   /* bike icon of a rider */
extern const char lbl_8026818C[];  /* "g3d_resanmscn_ac.h" */
extern const char lbl_80268170[];  /* "%s::%s: Object not valid." */
extern const char lbl_80268164[];  /* "ResAnmScn" */
extern const char lbl_803B11C0[8]; /* "ref" */
void Panic__Q24nw4r2dbFPCciPCce(const char *file, int line, const char *format, ...);
f32 Atan2FIdx__Q24nw4r4mathFff(f32 y, f32 x);
void Mtx34_SetTrans(MTX34 *self, const VEC3 *trans);
void Mtx34_RotateY(MTX34 *self, f32 radians);
void Mtx34_Scale(MTX34 *self, const VEC3 *scale);
ResAnmScnData *G3dResource_GetResAnmScnByIndex(void *resource, s32 index);
s32 nw4r_g3d_ResAnmScn_HasResAnmCamera(ResAnmScnData **scene);
ResAnmCamera *nw4r_g3d_ResAnmScn_GetResAnmCamera_idx(ResAnmScnData **scene, s32 index);
void GetAnmResult__Q34nw4r3g3d12ResAnmCameraCFPQ34nw4r3g3d15CameraAnmResultf(ResAnmCamera **camera, CameraAnmResult *result, f32 frame);
SceneLayer *SceneManager_GetLayer(SceneManager *self, s32 layer);
void SceneLayer_SetFovy(SceneLayer *self, f32 fovy);
VEC3 Stage_GetGoalPost(StageView *self, s32 index);
void Stage_GetGridPosition(StageView *self, s32 index, VEC3 *pos, f32 *angle);
s32 Stage_CheckHit(StageView *self, CourseRay *ray);
void Racer_SetFlags(RacerView *self, u32 flags);
void Racer_ClearFlags(RacerView *self, u32 flags);
void RaceVoice_RequestNavi(void *self, s32 kind, s32 naviNo, s32 variant);
void RaceRankingHud_SetSlot(void *self, s32 row, s32 characterId, s32 playerIcon, s32 bikeIcon, s32 unk5);
void RaceRankingHud_SetSlotText(void *self, s32 row, const char *name, const char *bikeName);
void RaceRankingHud_Command(void *self, s32 command);

struct RacerSetup {
    s32 unk0;
    s32 characterId; /* 0x04 */
    u8 unk8[0x8];
    s32 startRank; /* 0x10 */
    u8 unk14[0x18];
    const char *name;     /* 0x2C */
    const char *bikeName; /* 0x30 */
};
struct StartSetup {
    s32 mode;
    s32 unk4;
    u32 flags; /* 0x08 */
    u8 unkC[0x20];
    RacerSetup racers[8]; /* 0x2C */
};
struct StartHud {
    u8 unk0[0x78];
    void *rankingHud; /* 0x78 */
};
/* the part of RaceManager used by the start camera */
struct StartRaceManager {
    StartSetup *setup; /* 0x00 */
    u8 unk4[0x4];
    RacerView *racers[8]; /* 0x08 */
    StageView *stage;     /* 0x28 */
    u8 unk2C[0x1C];
    void *voice; /* 0x48 */
    u8 unk4C[0x4];
    StartHud *hud; /* 0x50 */
    u8 unk54[0x1C];
    VEC3 cameraPos;    /* 0x70 */
    VEC3 cameraTarget; /* 0x7C */
    u8 unk88[0x4];
    void *startCamResource; /* 0x8C */
    s32 introLength;        /* 0x90 */
    MTX34 startCamMtx;      /* 0x94 */
    u8 unkC4[0x4];
    s32 state; /* 0xC8 */
    u8 unkCC[0x8];
    s32 introStep; /* 0xD4 */
    u8 unkD8[0x4];
    s32 racerCount; /* 0xDC */
    u8 unkE0[0x4];
    s32 timer; /* 0xE4 */
    u8 unkE8[0x4];
    s32 humanCount; /* 0xEC */
};

/* the rider has a model effect: its model stays hidden during the start camera */
static inline s32 HasModelEffect(StartRaceManager *self, s32 no) {
    s32 result = 0;
    s32 j;
    const s8 *rider = lbl_803B2D60;

    for (j = 0; j < 6; j++, rider++) {
        if (*rider == self->setup->racers[no].characterId) {
            result = 1;
            break;
        }
    }
    return result;
}

static inline s32 ResAnmScn_GetFrameCount(ResAnmScnData *scene) {
    if (scene == NULL) {
        Panic__Q24nw4r2dbFPCciPCce(lbl_8026818C, 0x28, lbl_80268170, lbl_80268164, lbl_803B11C0);
    }
    return scene->frameCount;
}

static inline f32 Atan2Rad(f32 y, f32 x) {
    return 0.024543693f * Atan2FIdx__Q24nw4r4mathFff(y, x);
}

static inline void SetLayerFovy(SceneLayer *skyLayer, SceneLayer *effectLayer, SceneLayer *farLayer, SceneLayer *mainLayer, f32 fovy) {
    SceneLayer_SetFovy(mainLayer, fovy);
    SceneLayer_SetFovy(farLayer, fovy);
    SceneLayer_SetFovy(effectLayer, fovy);
    SceneLayer_SetFovy(skyLayer, fovy);
}

/* starts the camera flight along the starting grid; the camera animation is placed on the goal
   line, sideways in the middle of the first two grid positions */
void RaceManager_StartStartCamera(StartRaceManager *self) {
    s32 i;
    s32 j;
    s32 k;
    void *rankingHud;

    self->state = 3;
    for (i = 0; i < self->racerCount; i++) {
        s32 hidden = HasModelEffect(self, i);

        if (hidden) {
            Racer_SetFlags(self->racers[i], 0x10000000);
        } else {
            Racer_ClearFlags(self->racers[i], 0x10000000);
        }
    }
    self->introStep = 3;
    self->introLength = ResAnmScn_GetFrameCount(G3dResource_GetResAnmScnByIndex(self->startCamResource, 0));
    self->timer = 0;

    VEC3 goalPos = Stage_GetGoalPost(self->stage, 1);
    VEC3 goalEnd = Stage_GetGoalPost(self->stage, 0);
    VEC3 direction = Vec3_Normalize(goalEnd - goalPos);
    f32 distance = 0.0f;

    for (j = 0; j < 2; j++) {
        VEC3 gridPos;
        f32 gridAngle;

        Stage_GetGridPosition(self->stage, j, &gridPos, &gridAngle);
        VEC3 offset = gridPos - goalPos;

        distance += 0.5f * Vec3_Dot(offset, direction);
    }
    VEC3 camPos = direction * distance + goalPos;
    CourseRay ray;

    ray.start = camPos * 10.0f;
    ray.start.y += 100.0f;
    ray.end = ray.start;
    ray.end.y -= 3000.0f;
    if (Stage_CheckHit(self->stage, &ray)) {
        camPos.y = 0.1f * ray.hitPos.y + 1.0f;
    }
    f32 angle = Atan2Rad(direction.x, direction.z) - 1.5707964f;

    Mtx34_SetTrans(&self->startCamMtx, &camPos);
    Mtx34_RotateY(&self->startCamMtx, angle);
    Mtx34_Scale(&self->startCamMtx, &VEC3(0.1f, 0.1f, 0.1f));

    s32 variant = 0;

    if (self->setup->flags & 1) {
        variant = 1;
    }
    RaceVoice_RequestNavi(self->voice, 1, variant, -1);

    ResAnmScnData *scene = G3dResource_GetResAnmScnByIndex(self->startCamResource, 0);

    if (scene != NULL && nw4r_g3d_ResAnmScn_HasResAnmCamera(&scene)) {
        CameraAnmResult result;
        ResAnmCamera *camera = nw4r_g3d_ResAnmScn_GetResAnmCamera_idx(&scene, 0);

        GetAnmResult__Q34nw4r3g3d12ResAnmCameraCFPQ34nw4r3g3d15CameraAnmResultf(&camera, &result, self->timer);
        VEC3 pos = result.pos;
        VEC3 target;

        target.x = result.target.x;
        target.y = result.target.y;
        target.z = result.target.z;
        f32 fovy = result.fovy;

        self->cameraPos = pos;
        self->cameraTarget = target;
        SceneLayer *mainLayer = SceneManager_GetLayer(g_sceneManager, 10);

        SetLayerFovy(SceneManager_GetLayer(g_sceneManager, 2), SceneManager_GetLayer(g_sceneManager, 20), SceneManager_GetLayer(g_sceneManager, 6), mainLayer, fovy);
    }
    rankingHud = self->hud->rankingHud;
    for (k = 0; k < self->racerCount; k++) {
        s32 playerIcon = k;

        if (k >= self->humanCount) {
            playerIcon = 4;
        }
        s32 row = self->setup->racers[k].startRank;
        s32 characterId = self->setup->racers[k].characterId;

        RaceRankingHud_SetSlot(rankingHud, row, characterId, playerIcon, lbl_80244B18[characterId], 0);
        RaceRankingHud_SetSlotText(rankingHud, row, self->setup->racers[k].name, self->setup->racers[k].bikeName);
    }
    RaceRankingHud_Command(rankingHud, 1);
}
}
#pragma cplusplus reset
