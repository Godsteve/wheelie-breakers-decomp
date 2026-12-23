/* game/race1/race_race_manager_2__80042DD4.c: RaceManager_UpdateStartCamera. Belongs to game/race1/race_race_manager_2.c, kept apart because its declarations differ from its neighbours'. */
/* 80042DD4 size 0x5E8 tested: state 3 handler, plays the scene animation cameras | live: off: picture (line-up list) stands still for 10 s in state 3 */
#include "wb/race1.h"

#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
extern void *g_padManager;
extern void *g_sceneManager;
s32 Pad_IsTrigAny(void *padManager, u32 buttons);
void *SceneManager_GetLayer(void *sceneManager, s32 layer);
void SceneManager_SetFadeEnabled(void *sceneManager, s32 enabled);
void SceneManager_SetFadeColor(void *sceneManager, u8 red, u8 green, u8 blue, u8 alpha);
typedef struct CameraAnmResult {
    u32 flags;
    s32 projType;
    RaceVec3 pos;    /* 0x8 */
    f32 unk14[3];
    RaceVec3 target; /* 0x20 */
    f32 unk2C;
    f32 fovy;        /* 0x30 */
    f32 unk34;
} CameraAnmResult;
typedef struct RaceManagerIntroView {
    u8 unk0[0x6C];
    u8 captureAlpha;        /* 0x6C */
    u8 unk6D[0x1F];
    void *startCamResource; /* 0x8C */
    s32 introAnimLength;    /* 0x90 */
} RaceManagerIntroView;
#define VIEW(self) ((RaceManagerIntroView *)(self))
extern s8 lbl_803B2D60[6]; /* riders with a model effect */
void SceneManager_RequestCapture(void *sceneManager);
void SceneManager_SetCaptureDraw(void *sceneManager, s32 enabled, u8 alpha);
void SceneLayer_SetFovy(void *layer, f32 fovy);
void *G3dResource_GetResAnmScnByIndex(void *resource, s32 index);
s32 nw4r_g3d_ResAnmScn_HasResAnmCamera(void **scene);
void *nw4r_g3d_ResAnmScn_GetResAnmCamera_idx(void **scene, s32 index);
void GetAnmResult__Q34nw4r3g3d12ResAnmCameraCFPQ34nw4r3g3d15CameraAnmResultf(void **camera, CameraAnmResult *result, f32 frame);
void Racer_ClearFlags(void *racer, u32 flags);
void Racer_StartModelEffect(void *racer);
void Racer_ReattachAnims(void *racer);
void RaceHud_Update(void *hud);
void RaceRankingHud_Command(void *hud, s32 command);
s32 RaceVoice_IsNaviPlaying(void *voice);
extern void *gSoundManager;
void SoundManager_Stop(void *manager, void *handle, s32 frames);
void SoundManager_Prepare(void *manager, s32 sound, void *handle, s32 a, s32 b);
void RaceCollision_Clear(void *collision);
void RaceCollision_Resolve(void *collision);
void Racer_Update(void *racer, void *collision, s32 a, s32 b);
void Racer_Lock(void *racer);
void RaceVoice_PrepareLine(void *voice, s32 line);
void RaceManager_ResetRace(RaceManager *self);
void RaceManager_SetupViewports(RaceManager *self);

static inline void StartFade(RaceManager *self, s32 type, s32 length) {
    void *sceneManager;

    self->fading = 1;
    self->fadeType = type;
    self->fadeLength = length;
    self->fadeFrame = 0;
    if (self->fadeType == 0) {
        self->unk2DC[0] = 0;
    } else {
        self->unk2DC[0] = 255;
    }
    sceneManager = g_sceneManager;
    SceneManager_SetFadeEnabled(sceneManager, 1);
    SceneManager_SetFadeColor(sceneManager, 0, 0, 0, self->unk2DC[0]);
}

static inline void PrepareBgm(RaceManager *self) {
    self->state = 4;
    SoundManager_Stop(gSoundManager, &self->bgmHandle, 150);
    self->bgmHandle = 0;
    if (self->setup->bgmNo >= 0) {
        SoundManager_Prepare(gSoundManager, self->setup->bgmNo, &self->bgmHandle, 0, 0);
    }
    if (self->setup->mode != 4) {
        RaceVoice_PrepareLine(self->voice, 98);
    }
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

/* Runs the camera scene at the start line with all racers, in the steps 3 to 6: camera animation, cross-fade to
 * the bikes, short wait, fade out. Then the race is reset and waits for its music. */
void RaceManager_UpdateStartCamera(RaceManager *self) {
    s32 finished = 0;
    s32 racerNo;
    s32 i;

    RaceCollision_Clear(self->collision);
    for (racerNo = 0; racerNo < self->racerCount; racerNo++) {
        Racer_Update(self->racers[racerNo], self->collision, 0, 1);
    }
    RaceCollision_Resolve(self->collision);
    /* Step 3: the camera follows an animation from a file. */
    if (self->introStep == 3) {
        void *scene = G3dResource_GetResAnmScnByIndex(VIEW(self)->startCamResource, 0);
        void *camera;

        if (scene != NULL && nw4r_g3d_ResAnmScn_HasResAnmCamera(&scene)) {
            CameraAnmResult result;
            RaceVec3 pos;
            RaceVec3 target;
            f32 fovy;
            void *skyLayer;
            void *mainLayer;
            void *farLayer;
            void *effectLayer;

            camera = nw4r_g3d_ResAnmScn_GetResAnmCamera_idx(&scene, 0);
            /* Read position, target and field of view for this frame. */
            GetAnmResult__Q34nw4r3g3d12ResAnmCameraCFPQ34nw4r3g3d15CameraAnmResultf(&camera, &result, self->timer);
            pos = result.pos;
            target.x = result.target.x;
            target.y = result.target.y;
            target.z = result.target.z;
            fovy = result.fovy;
            self->cameraPos.x = pos.x;
            self->cameraPos.y = pos.y;
            self->cameraPos.z = pos.z;
            self->cameraTarget.x = target.x;
            self->cameraTarget.y = target.y;
            self->cameraTarget.z = target.z;
            mainLayer = SceneManager_GetLayer(g_sceneManager, 10);
            farLayer = SceneManager_GetLayer(g_sceneManager, 6);
            effectLayer = SceneManager_GetLayer(g_sceneManager, 20);
            skyLayer = SceneManager_GetLayer(g_sceneManager, 2);
            /* The same field of view for all layers of the first view. */
            SceneLayer_SetFovy(mainLayer, fovy);
            SceneLayer_SetFovy(farLayer, fovy);
            SceneLayer_SetFovy(effectLayer, fovy);
            SceneLayer_SetFovy(skyLayer, fovy);
        }
        if (self->timer == VIEW(self)->introAnimLength - 1) {
            /* Last frame: keep the picture for the cross-fade. */
            SceneManager_RequestCapture(g_sceneManager);
        } else if (self->timer >= VIEW(self)->introAnimLength) {
            /* Show the racers (0x10000000 = hidden) and start their effects. */
            self->introStep = 4;
            self->timer = 0;
            VIEW(self)->introAnimLength = 60;
            for (i = 0; i < self->racerCount; i++) {
                Racer_ClearFlags(self->racers[i], 0x10000000);
                if (HasModelEffect(self, i)) {
                    Racer_StartModelEffect(self->racers[i]);
                }
            }
            SceneManager_SetCaptureDraw(g_sceneManager, 1, 255);
        }
    /* Step 4: fade the kept picture out in 60 frames. */
    } else if (self->introStep == 4) {
        VIEW(self)->captureAlpha = (s32)(255.0f * (1.0f - (f32)self->timer / VIEW(self)->introAnimLength));
        SceneManager_SetCaptureDraw(g_sceneManager, 1, VIEW(self)->captureAlpha);
        if (self->timer >= VIEW(self)->introAnimLength) {
            SceneManager_SetCaptureDraw(g_sceneManager, 0, VIEW(self)->captureAlpha);
            self->introStep = 5;
            self->timer = 0;
            VIEW(self)->introAnimLength = 60;
        }
    /* Step 5: wait for 60 frames, then fade out. */
    } else if (self->introStep == 5) {
        if (self->timer >= VIEW(self)->introAnimLength) {
            self->introStep = 6;
            StartFade(self, 0, 10);
        }
    /* Step 6: the fade is over. */
    } else if (self->fadeLength <= self->fadeFrame) {
        finished = 1;
    }
    self->timer++;
    /* Wait for the announcer too, then put everything at the start and hold the racers. */
    if (finished && !RaceVoice_IsNaviPlaying(self->voice)) {
        RaceManager_ResetRace(self);
        {
            s32 i;

            for (i = 0; i < self->racerCount; i++) {
                Racer_Lock(self->racers[i]);
            }
        }
        PrepareBgm(self);
        RaceManager_SetupViewports(self);
        {
            s32 i;

            for (i = 0; i < self->racerCount; i++) {
                Racer_ClearFlags(self->racers[i], 0x30000000);
                if (HasModelEffect(self, i)) {
                    Racer_ReattachAnims(self->racers[i]);
                }
            }
        }
        RaceRankingHud_Command(self->hud->part78, 0);
    }
    RaceHud_Update(self->hud);
}
