/* game/engine/race_race_manager__8003D1CC.c: RaceManager_Init. Belongs to game/engine/race_race_manager.c, kept apart because its declarations differ from its neighbours'. */
/* 8003D1CC size 0xDC0 proven: creates racers, stage, cameras, ranking, HUD, projectiles */
#include "wb/engine.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#pragma use_lmw_stmw off
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/nw4r_vec3.h"
extern "C" {
/* resource wrappers of nw4r::g3d: one pointer each */
typedef struct ResAnmScn {
    void *data;
} ResAnmScn;
typedef struct ResAnmCamera {
    void *data;
} ResAnmCamera;
/* nw4r::g3d::CameraAnmResult */
typedef struct CameraAnmResult {
    u32 flags;    /* 0x0 */
    s32 projType; /* 0x4 */
    VEC3 pos;     /* 0x8 */
    f32 aspect;   /* 0x14 */
    f32 nearZ;    /* 0x18 */
    f32 farZ;     /* 0x1C */
    _VEC3 target; /* 0x20 */
    f32 twist;    /* 0x2C */
    f32 fovy;     /* 0x30 */
    f32 height;   /* 0x34 */
} CameraAnmResult;
typedef struct BikeParamView {
    u8 unk0[0x28];
    f32 cameraDistance;     /* 0x28 */
    f32 cameraHeight;       /* 0x2C */
    f32 cameraAngle;        /* 0x30 degrees */
    u8 unk34[0x74];
    VEC3 backPosition[2];   /* 0xA8 rear view camera; [1] is for character 0 */
    VEC3 backTarget[2];     /* 0xC0 */
    VEC3 backPositionB[2];  /* 0xD8 */
    VEC3 backTargetB[2];    /* 0xF0 */
    u8 unk108[0x214];
    s32 racerType;          /* 0x31C */
} BikeParamView;
typedef struct StageView {
    u8 unk0[0x430];
    void *hitGroup; /* 0x430 */
} StageView;
typedef struct SoundManagerView {
    u8 unk0[0x795];
    u8 unk795;       /* 0x795 */
    u8 unk796[0x562];
    f32 soundRange;  /* 0xCF8 */
    f32 unkCFC;      /* 0xCFC */
    f32 listenerDistance; /* 0xD00 */
} SoundManagerView;
typedef struct GameDataView {
    u8 unk0[0x7D4C];
    u8 preferHighRate; /* 0x7D4C */
} GameDataView;
typedef struct VoiceView {
    u8 unk0[0x1E0];
    RaceManager *raceManager; /* 0x1E0 */
    u8 unk1E4;                /* 0x1E4 */
    u8 unk1E5;                /* 0x1E5 */
} VoiceView;
typedef struct RaceHudView {
    u8 unk0[0x88];
    void *racerStatus; /* 0x88 RacerStatusHud */
    void *map;         /* 0x8C CRaceMapHud */
} RaceHudView;
typedef struct ShotData {
    u8 unk0[0x140];
} ShotData;
typedef struct RacerInitView {
    u8 unk0[0x18];
    void *aiData;        /* 0x18 RaceAIData */
    u8 unk1C[0x55D];
    u8 hasModelEffect;   /* 0x579 */
} RacerInitView;
typedef struct CameraInitView {
    u8 unk0[0x2C];
    void *ranking; /* 0x2C */
} CameraInitView;
/* fields of RaceManager that the shared header does not name yet */
typedef struct InitView {
    u8 unk0[0x44];
    ShotData *shots;      /* 0x44 */
    VoiceView *voice;     /* 0x48 */
    void *collision;      /* 0x4C */
    RaceHudView *hud;     /* 0x50 */
    void *aiData;         /* 0x54 */
    void *introResource;  /* 0x58 */
    void *chrStartCamResource; /* 0x5C */
    void *introModel;     /* 0x60 */
    u8 unk64[4];
    void *introAnm;       /* 0x68 */
    u8 unk6C[4];
    VEC3 cameraPos;       /* 0x70 */
    VEC3 cameraTarget;    /* 0x7C */
    u8 unk88[4];
    void *startCamResource; /* 0x8C */
    u8 unk90[0x6C];
    u8 replay;            /* 0xFC */
    u8 unkFD[3];
    s32 tutorialStep;     /* 0x100 */
    u8 unk104[4];
    u8 unk108;            /* 0x108 */
    u8 unk109[0x2FB];
    s32 unk404;           /* 0x404 */
    u8 unk408[8];
    u8 unk410;            /* 0x410 */
} InitView;
#define VIEW(self) ((InitView *)(self))

extern const s8 lbl_803B2D60[6]; /* riders with a model effect */
extern CLwGraphics *g_graphics;
extern GameDataView *gGameData;
extern void *g_sceneManager;
extern SoundManagerView *gSoundManager;
void *operator_new(u32 size, s32 heap);
void *operator_new_array(u32 size, s32 heap);
void *__construct_new_array(void *array, void *ctor, void *dtor, u32 size, u32 count);
void CLwGraphics_SetHalfRate(CLwGraphics *self, s32 enabled);
void CLwGraphics_SetThirdRate(CLwGraphics *self, s32 enabled);
void *ReplayRecorder_ctor(void *self);
void ReplayRecorder_Init(void *self);
void *Stage_ctor(void *self);
void Stage_Init(void *self, void *resource, s32 stageNo, s32 viewCount);
void Stage_Reset(void *self);
void Stage_GetGridPosition(void *self, s32 gridNo, VEC3 *pos, f32 *angle);
void Stage_ApplySceneAnim(void *self);
void *RaceAIData_ctor(void *self);
void RaceAIData_Load(void *self, void *resource, RaceSetup *setup);
void *Racer_ctor(void *self);
void Racer_LoadModels(Racer *self, s32 index, RaceRacerSetup *entry, void *resource, void *recorder);
BikeParamView *RaceResource_GetBikeParam(void *resource, s32 racerNo);
void Racer_InitPhysics(Racer *self, BikeParamView *param);
void Racer_SetStartPos(Racer *self, VEC3 pos, f32 angle);
void Racer_SetRank(Racer *self, s32 rank);
void Racer_InitDuel(Racer *self, void *deck);
void Racer_SetStage(Racer *self, void *stage);
void Racer_SetRaceManager(Racer *self, RaceManager *manager);
void Racer_SetRaceVoice(Racer *self, void *voice);
void Racer_DrawCard(Racer *self, s32 normalDraw, s32 instant, s32 useBonus);
void Racer_StartEngineSound(Racer *self);
void Racer_Lock(Racer *self);
void *RaceCamera_ctor(void *self);
void RaceCamera_SetResources(RaceCamera *self, void *resource);
void RaceCamera_SetTarget(RaceCamera *self, Racer *racer);
void RaceCamera_SetBehindParams(RaceCamera *self, f32 distance, f32 height, f32 angle);
void RaceCamera_SetStage(RaceCamera *self, void *stage);
void RaceCamera_SetBackEyeOffset(RaceCamera *self, const VEC3 *offset, s32 index);
void RaceCamera_SetBackTargetOffset(RaceCamera *self, const VEC3 *offset, s32 index);
void *Shot_ctor(void *self);
void *Shot_dtor(void *self, s16 inCharge);
void Shot_SetStage(void *self, void *stage);
void Shot_SetRace(void *self, RaceManager *manager);
void Shot_SetFiles(void *self, void *resource);
void *RaceRanking_ctor(void *self);
void RaceRanking_Init(void *self, RaceSetup *setup, void *stage, RaceManager *manager);
void RaceRanking_Reset(void *self);
void *RaceCollision_ctor(void *self);
void RaceCollision_SetHitGroup(void *self, void *hitGroup);
void *RaceVoice_ctor(void *self);
void RaceVoice_SetRider(void *self, s16 racerNo, s16 characterId, s32 isHuman);
void *RaceResource_GetIntroBase(void *resource);
void *RaceResource_GetChrStartCam(void *resource);
void *RaceResource_GetStartCam(void *resource);
void *Model_ctorFile(void *self, void *file, s32 index);
void Model_SetOutlineIds(void *self, s32 firstId);
void *Model_GetResFile(void *self);
void *G3dResource_ctor(void *self, void *file);
void *G3dResource_GetResAnmScnByIndex(void *self, s32 index);
void *Anm_ctorIndex(void *self, void *resource, void *model, s32 kind, s32 index, s32 attach);
void Bind__Q34nw4r3g3d9ResAnmScnFQ34nw4r3g3d9ResAnmScn(ResAnmScn *self, ResAnmScn target);
s32 nw4r_g3d_ResAnmScn_HasResAnmCamera(const ResAnmScn *self);
void *nw4r_g3d_ResAnmScn_GetResAnmCamera_idx(const ResAnmScn *self, s32 index);
void GetAnmResult__Q34nw4r3g3d12ResAnmCameraCFPQ34nw4r3g3d15CameraAnmResultf(const ResAnmCamera *self, CameraAnmResult *result, f32 frame);
void *SceneManager_GetLayer(void *sceneManager, s32 layer);
void SceneManager_SetPreDrawCallback(void *sceneManager, void *callback, void *param);
void SceneManager_SetFadeEnabled(void *sceneManager, s32 enabled);
void SceneManager_SetFadeColor(void *sceneManager, u8 red, u8 green, u8 blue, u8 alpha);
void SceneLayer_SetFovy(void *layer, f32 fovy);
void SceneLayer_SetCameraPos(void *layer, VEC3 pos);
void SceneLayer_SetCameraTarget(void *layer, VEC3 target);
void *RaceHud_ctor(void *self);
void RaceHud_Init(RaceHudView *self, void *resource, s32 playerCount);
void RaceHud_Setup(RaceHudView *self);
void RacerStatusHud_SetRacer(void *self, s32 slot, s32 characterId, s32 icon);
void RacerStatusHud_SetVisible(void *self, s32 racerNo, s32 value);
void CRaceMapHud_SetCourse(void *self, s32 course);
void CRaceMapHud_SetRacerIcon(void *self, s32 slot, s32 kind);
void CRaceMapHud_SetLapCount(void *self, s32 playerNo);
void CRaceMapHud_SetVisible(void *self, s32 visible);
void SoundManager_SetListenerCount(void *self, s32 count);
void SoundManager_SetSoundAreaListenerCount(void *self, s32 count);
void RaceManager_PreDrawCallback(void *param);
void RaceManager_ResetRace(RaceManager *self);
void RaceManager_SetupViewports(RaceManager *self);
void RaceManager_SetupTutorialStep(RaceManager *self);
void RaceManager_StartStageIntro(RaceManager *self);

static inline void StartFade(RaceManager *self, s32 type, s32 length) {
    void *sceneManager;

    self->fadeOut = 1;
    self->fadeState = type;
    self->fadeFrames = length;
    self->fadeCounter = 0;
    if (self->fadeState == 0) {
        self->fadeAlpha = 0;
    } else {
        self->fadeAlpha = 255;
    }
    sceneManager = g_sceneManager;
    SceneManager_SetFadeEnabled(sceneManager, 1);
    SceneManager_SetFadeColor(sceneManager, 0, 0, 0, self->fadeAlpha);
}

static inline s32 HasModelEffect(RaceManager *self, s32 no) {
    s32 result = 0;
    s32 i;

    for (i = 0; i < 6; i++) {
        if (lbl_803B2D60[i] == self->setup->racers[no].characterId) {
            result = 1;
            break;
        }
    }
    return result;
}

static inline void SetSoundListeners(RaceManager *self) {
    SoundManagerView *manager = gSoundManager;

    SoundManager_SetListenerCount(manager, self->viewCount);
    SoundManager_SetSoundAreaListenerCount(manager, self->viewCount);
    manager->soundRange = 250.0f;
    manager->unkCFC = 250.0f;
    manager->listenerDistance = 50.0f;
}

/* builds stage, racers, cameras, shots, ranking, voices and displays of a race */
void RaceManager_Init(RaceManager *self, void *resource, RaceSetup *setup) {
    s32 i;

    self->resource = resource;
    self->setup = setup;
    self->viewCount = 0;
    for (i = 0; i < setup->racerCount; i++) {
        if (setup->racers[i].type != 1) {
            self->viewCount++;
        }
    }
    self->stepsPerFrame = 1;
    VIEW(self)->unk410 = 1;
    CLwGraphics_SetHalfRate(g_graphics, 1);
    self->stepsPerFrame = 2;
    {
        s32 humans = 0;
        s32 i;

        for (i = 0; i < setup->racerCount; i++) {
            if (setup->racers[i].type == 0) {
                humans++;
            }
        }

        if (humans >= 4 || (humans == 2 && setup->racerCount > 6) || (setup->racerCount == 8 && setup->stageId == 0)) {
            CLwGraphics_SetThirdRate(g_graphics, 1);
            self->stepsPerFrame = 3;
        }
    }
    if (gGameData->preferHighRate) {
        if (self->viewCount == 1 && setup->racerCount <= 2) {
            CLwGraphics_SetHalfRate(g_graphics, 0);
            self->stepsPerFrame = 1;
        }
        if (self->stepsPerFrame == 3) {
            CLwGraphics_SetHalfRate(g_graphics, 1);
            self->stepsPerFrame = 2;
        }
    }
    {
        void *object = operator_new(0x1C, 1);

        if (object != NULL) {
            object = ReplayRecorder_ctor(object);
        }
        self->object40 = object;
        ReplayRecorder_Init(object);
        object = operator_new(0x2924, 1);
        if (object != NULL) {
            object = Stage_ctor(object);
        }
        self->stage = object;
        Stage_Init(object, self->resource, setup->stageId, self->viewCount);
        Stage_Reset(self->stage);
        object = operator_new(0xC, 1);
        if (object != NULL) {
            object = RaceAIData_ctor(object);
        }
        VIEW(self)->aiData = object;
        RaceAIData_Load(object, self->resource, setup);
    }
    self->racerCount = setup->racerCount;
    self->viewCount = 0;
    self->humanCount = 0;
    for (i = 0; i < setup->racerCount; i++) {
        s32 hasCamera;
        BikeParamView *param;
        VEC3 pos;
        f32 angle;
        Racer *racer = (Racer *)operator_new(0x5CC, 1);

        if (racer != NULL) {
            racer = (Racer *)Racer_ctor(racer);
        }
        self->racers[i] = racer;
        hasCamera = 1;
        if (setup->racers[i].type == 1) {
            hasCamera = 0;
        } else {
            self->humanCount++;
        }
        Racer_LoadModels(self->racers[i], i, &setup->racers[i], self->resource, self->object40);
        param = RaceResource_GetBikeParam(resource, i);
        param->racerType = setup->racers[i].type;
        Racer_InitPhysics(self->racers[i], param);
        Stage_GetGridPosition(self->stage, setup->racers[i].startPosition, &pos, &angle);
        Racer_SetStartPos(self->racers[i], pos, angle);
        Racer_SetRank(self->racers[i], setup->racers[i].startPosition);
        Racer_InitDuel(self->racers[i], setup->racers[i].deck);
        Racer_SetStage(self->racers[i], self->stage);
        Racer_SetRaceManager(self->racers[i], self);
        ((RacerInitView *)self->racers[i])->aiData = VIEW(self)->aiData;
        if (hasCamera) {
            f32 distance = param->cameraDistance;
            f32 height = param->cameraHeight;
            f32 cameraAngle = 3.1415927f * param->cameraAngle / 180.0f;
            RaceCamera *camera = (RaceCamera *)operator_new(0x3C, 0);

            if (camera != NULL) {
                camera = (RaceCamera *)RaceCamera_ctor(camera);
            }
            self->cameras[i] = camera;
            RaceCamera_SetResources(camera, resource);
            RaceCamera_SetTarget(self->cameras[i], self->racers[i]);
            RaceCamera_SetBehindParams(self->cameras[i], distance, height, cameraAngle);
            RaceCamera_SetStage(self->cameras[i], self->stage);
            if (self->setup->racers[i].characterId == 0) {
                RaceCamera_SetBackEyeOffset(self->cameras[i], &param->backPosition[1], 0);
                RaceCamera_SetBackTargetOffset(self->cameras[i], &param->backTarget[1], 0);
                RaceCamera_SetBackEyeOffset(self->cameras[i], &param->backPositionB[1], 1);
                RaceCamera_SetBackTargetOffset(self->cameras[i], &param->backTargetB[1], 1);
            } else {
                RaceCamera_SetBackEyeOffset(self->cameras[i], &param->backPosition[0], 0);
                RaceCamera_SetBackTargetOffset(self->cameras[i], &param->backTarget[0], 0);
                RaceCamera_SetBackEyeOffset(self->cameras[i], &param->backPositionB[0], 1);
                RaceCamera_SetBackTargetOffset(self->cameras[i], &param->backTargetB[0], 1);
            }
            self->viewCount++;
        }
        ((RacerInitView *)self->racers[i])->hasModelEffect = HasModelEffect(self, i);
    }
    self->viewCountCopy = self->viewCount;
    if (self->setup->unk4 == 1) {
        ((RacerInitView *)self->racers[0])->hasModelEffect = 1;
    }
    VIEW(self)->shots = (ShotData *)__construct_new_array(operator_new_array(sizeof(ShotData) * 50 + 16, 1), Shot_ctor, Shot_dtor, sizeof(ShotData), 50);
    {
        s32 i;

        for (i = 0; i < 50; i++) {
            Shot_SetStage(&VIEW(self)->shots[i], self->stage);
            Shot_SetRace(&VIEW(self)->shots[i], self);
            Shot_SetFiles(&VIEW(self)->shots[i], self->resource);
        }
    }
    {
        void *ranking = operator_new(0x224, 1);

        if (ranking != NULL) {
            ranking = RaceRanking_ctor(ranking);
        }
        self->ranking = ranking;
        RaceRanking_Init(ranking, self->setup, self->stage, self);
        RaceRanking_Reset(self->ranking);
    }
    {
        s32 i;

        for (i = 0; i < self->viewCount; i++) {
            ((CameraInitView *)self->cameras[i])->ranking = self->ranking;
        }
    }
    {
        void *collision = operator_new(0x10, 1);

        if (collision != NULL) {
            collision = RaceCollision_ctor(collision);
        }
        VIEW(self)->collision = collision;
        RaceCollision_SetHitGroup(collision, ((StageView *)self->stage)->hitGroup);
    }
    {
        VoiceView *voice = (VoiceView *)operator_new(0x1FC, 1);

        if (voice != NULL) {
            voice = (VoiceView *)RaceVoice_ctor(voice);
        }
        VIEW(self)->voice = voice;
        voice->raceManager = self;
    }
    {
        s32 i;

        for (i = 0; i < self->racerCount; i++) {
            s32 isHuman;

            Racer_SetRaceVoice(self->racers[i], VIEW(self)->voice);
            isHuman = 0;
            if (i < self->humanCount) {
                isHuman = 1;
            }
            RaceVoice_SetRider(VIEW(self)->voice, i, self->setup->racers[i].characterId, isHuman);
        }
    }
    if (self->setup->stageId != 0) {
        VIEW(self)->voice->unk1E4 = 0;
    }
    if (self->setup->raceMode == 2) {
        gSoundManager->unk795 = 0;
    }
    if (self->setup->unk4 != 2) {
        void *file = RaceResource_GetIntroBase(self->resource);
        void *object = operator_new(0x34, 1);

        if (object != NULL) {
            object = Model_ctorFile(object, file, 0);
        }
        VIEW(self)->introModel = object;
        Model_SetOutlineIds(object, 0);
        object = operator_new(4, 1);
        if (object != NULL) {
            object = G3dResource_ctor(object, file);
        }
        VIEW(self)->introResource = object;
        if (VIEW(self)->introAnm == NULL) {
            object = operator_new(0x28, 1);
            if (object != NULL) {
                object = Anm_ctorIndex(object, VIEW(self)->introResource, VIEW(self)->introModel, 4, 0, 1);
            }
            VIEW(self)->introAnm = object;
        }
        file = RaceResource_GetChrStartCam(self->resource);
        object = operator_new(4, 1);
        if (object != NULL) {
            object = G3dResource_ctor(object, file);
        }
        VIEW(self)->chrStartCamResource = object;
        {
            ResAnmScn scene;

            scene.data = G3dResource_GetResAnmScnByIndex(Model_GetResFile(VIEW(self)->introModel), 0);
            if (scene.data != NULL) {
                Bind__Q34nw4r3g3d9ResAnmScnFQ34nw4r3g3d9ResAnmScn(&scene, scene);
                if (nw4r_g3d_ResAnmScn_HasResAnmCamera(&scene)) {
                    CameraAnmResult result;
                    ResAnmCamera camera;

                    camera.data = nw4r_g3d_ResAnmScn_GetResAnmCamera_idx(&scene, 0);
                    GetAnmResult__Q34nw4r3g3d12ResAnmCameraCFPQ34nw4r3g3d15CameraAnmResultf(&camera, &result, 0.0f);

                    VEC3 pos = result.pos;
                    VEC3 target = result.target;
                    f32 fovy = result.fovy;

                    VIEW(self)->cameraPos.x = pos.x;
                    VIEW(self)->cameraPos.y = pos.y;
                    VIEW(self)->cameraPos.z = pos.z;
                    VIEW(self)->cameraTarget.x = target.x;
                    VIEW(self)->cameraTarget.y = target.y;
                    VIEW(self)->cameraTarget.z = target.z;

                    void *mainLayer = SceneManager_GetLayer(g_sceneManager, 10);
                    void *farLayer = SceneManager_GetLayer(g_sceneManager, 6);
                    void *effectLayer = SceneManager_GetLayer(g_sceneManager, 20);
                    void *skyLayer = SceneManager_GetLayer(g_sceneManager, 2);

                    SceneLayer_SetFovy(mainLayer, fovy);
                    SceneLayer_SetFovy(farLayer, fovy);
                    SceneLayer_SetFovy(effectLayer, fovy);
                    SceneLayer_SetFovy(skyLayer, fovy);
                    SceneLayer_SetCameraPos(mainLayer, pos);
                    SceneLayer_SetCameraTarget(mainLayer, target);
                    SceneLayer_SetCameraPos(farLayer, pos);
                    SceneLayer_SetCameraTarget(farLayer, target);
                    SceneLayer_SetCameraPos(effectLayer, pos);
                    SceneLayer_SetCameraTarget(effectLayer, target);

                    VEC3 skyVec(0.0f, 0.0f, 0.0f);
                    SceneLayer_SetCameraPos(skyLayer, skyVec);
                    skyVec = target - pos;
                    SceneLayer_SetCameraTarget(skyLayer, skyVec);
                }
            }
        }
    } else {
        void *file = RaceResource_GetStartCam(self->resource);
        void *object = operator_new(4, 1);

        if (object != NULL) {
            object = G3dResource_ctor(object, file);
        }
        VIEW(self)->startCamResource = object;
    }
    {
        RaceHudView *hud = (RaceHudView *)operator_new(0xA0, 0);

        if (hud != NULL) {
            hud = (RaceHudView *)RaceHud_ctor(hud);
        }
        VIEW(self)->hud = hud;
        RaceHud_Init(hud, self->resource, self->humanCount);
        RaceHud_Setup(VIEW(self)->hud);
    }
    {
        s32 i;
        void *statusHud = VIEW(self)->hud->racerStatus;

        for (i = 0; i < 8; i++) {
            if (i < self->racerCount) {
                if (i < self->humanCount) {
                    RacerStatusHud_SetRacer(statusHud, i, self->setup->racers[i].characterId, i);
                } else {
                    RacerStatusHud_SetRacer(statusHud, i, self->setup->racers[i].characterId, 4);
                }
            } else {
                RacerStatusHud_SetRacer(statusHud, i, -1, 0);
            }
        }
    }
    {
        s32 i;
        void *mapHud = VIEW(self)->hud->map;

        CRaceMapHud_SetCourse(mapHud, self->setup->stageId);
        for (i = 0; i < self->racerCount; i++) {
            if (i < self->humanCount) {
                CRaceMapHud_SetRacerIcon(mapHud, i, i);
            } else {
                CRaceMapHud_SetRacerIcon(mapHud, i, 4);
            }
        }
        CRaceMapHud_SetLapCount(mapHud, self->setup->lapCount);
        CRaceMapHud_SetVisible(mapHud, 1);
    }
    VIEW(self)->replay = 0;
    VIEW(self)->unk404 = 0;
    VIEW(self)->tutorialStep = 0;
    VIEW(self)->unk108 = 0;
    self->soundEnabled = 1;
    SceneManager_SetPreDrawCallback(g_sceneManager, RaceManager_PreDrawCallback, self);
    SetSoundListeners(self);
    Stage_ApplySceneAnim(self->stage);
    RaceManager_ResetRace(self);
    StartFade(self, 1, 30);
    {
        s32 viewCount = self->viewCount;

        self->viewCount = 1;
        RaceManager_SetupViewports(self);
        self->viewCount = viewCount;
    }
    if (self->setup->mode == 4) {
        s32 i;

        self->state = 6;
        for (i = 0; i < self->racerCount; i++) {
            Racer_DrawCard(self->racers[i], 0, 1, 0);
            Racer_StartEngineSound(self->racers[i]);
        }
        RaceManager_SetupViewports(self);
    } else if (self->setup->mode == 2) {
        RacerStatusHud_SetVisible(VIEW(self)->hud->racerStatus, 0, 0);
        VIEW(self)->tutorialStep = 0;
        RaceManager_SetupViewports(self);
        RaceManager_SetupTutorialStep(self);
    } else if (self->setup->mode == 3) {
        s32 i;

        VIEW(self)->voice->unk1E5 = 1;
        for (i = 0; i < self->racerCount; i++) {
            Racer_Lock(self->racers[i]);
        }
        RaceManager_StartStageIntro(self);
    } else {
        s32 i;

        for (i = 0; i < self->racerCount; i++) {
            Racer_Lock(self->racers[i]);
        }
        RaceManager_StartStageIntro(self);
    }
}
}
#pragma cplusplus reset
