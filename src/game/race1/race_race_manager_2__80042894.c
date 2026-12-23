/* game/race1/race_race_manager_2__80042894.c: RaceManager_UpdateVsIntro. Belongs to game/race1/race_race_manager_2.c, kept apart because its declarations differ from its neighbours'. */
/* 80042894 size 0x540 tested: state 2 handler, uses c01_Start_Cam names | live: vs.s01: normal goes on to state 4; off: still state 2 after 20 s */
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
typedef struct RaceManagerIntroView {
    u8 unk0[0x6C];
    u8 captureAlpha; /* 0x6C */
} RaceManagerIntroView;
#define VIEW(self) ((RaceManagerIntroView *)(self))
extern void *gSoundManager;
extern char sStartCamNames[][32];
void SceneManager_RequestCapture(void *sceneManager);
void SceneManager_SetCaptureDraw(void *sceneManager, s32 enabled, u8 alpha);
void SoundManager_Stop(void *manager, void *handle, s32 frames);
void SoundManager_Prepare(void *manager, s32 sound, void *handle, s32 a, s32 b);
void RaceCollision_Clear(void *collision);
void RaceCollision_Resolve(void *collision);
void Racer_Update(void *racer, void *collision, s32 a, s32 b);
void Racer_SetFlags(void *racer, u32 flags);
void Racer_ClearFlags(void *racer, u32 flags);
void Racer_SetIntroPose(void *racer, s32 pose, s32 a);
void Racer_StartModelEffect(void *racer);
void Racer_StopModelEffect(void *racer);
void Racer_ReattachAnims(void *racer);
void Racer_Lock(void *racer);
void RaceHud_Update(void *hud);
void RaceRankingHud_Command(void *hud, s32 command);
s32 RaceVoice_IsFrontVoicePlaying(void *voice);
void RaceVoice_PrepareLine(void *voice, s32 line);
void *G3dResource_GetResAnmScnByName(G3dResource *resource, const char *name);
void Stage_GetGridPosition(Stage *stage, s32 gridNo, RaceVec3 *pos, f32 *angle);
void Stage_ApplySceneAnim(Stage *stage);
void Stage_SetLensFlareEnabled(Stage *stage, s32 a);
void RaceManager_ResetRace(RaceManager *self);
void RaceManager_SetupViewports(RaceManager *self);
void RaceManager_SetIntroRiderAnim(RaceManager *self, s16 riderId);
void RaceManager_UpdateIntroCamera(RaceManager *self, f32 frame, f32 angle);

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

static inline void SelectIntroCamera(RaceManager *self, s16 animNo, f32 angle) {
    if (animNo == 0 && self->setup->subMode == 1) {
        animNo = 16;
    }
    if (G3dResource_GetResAnmScnByName(self->resource5C, sStartCamNames[animNo]) != NULL) {
        self->introAnimNo = animNo;
        RaceManager_UpdateIntroCamera(self, 0.0f, angle);
    } else {
        self->introAnimNo = 0;
    }
}

static inline void ShowRankingHud(RaceManager *self) {
    void *hud = self->hud->part78;

    RaceRankingHud_Command(hud, 4);
    RaceRankingHud_Command(hud, 3);
}

/* Shows the two main opponents before the race, each for 180 frames, first racer 1 and then racer 0. After that
 * the race is reset and waits for its music. */
void RaceManager_UpdateVsIntro(RaceManager *self) {
    s32 finished;
    s32 i;

    RaceCollision_Clear(self->collision);
    for (i = 0; i < self->racerCount; i++) {
        Racer_Update(self->racers[i], self->collision, 0, 1);
    }
    RaceCollision_Resolve(self->collision);
    /* timer counts the 180 frames of one opponent down. */
    self->timer--;
    finished = 0;
    /* Sub mode 1 (Grand Prix): first the rider alone, then his bike appears with a cross-fade. */
    if (self->setup->subMode == 1) {
        /* Keep a picture of the screen that is faded out over the new one. */
        if (self->timer == 121) {
            SceneManager_RequestCapture(g_sceneManager);
        } else if (self->timer == 120) {
            if (self->introStep == 1) {
                /* Show the bike too (flag 0x20000000 hides it) and start its effect. */
                Racer_ClearFlags(self->racers[1], 0x20000000);
                Racer_SetIntroPose(self->racers[1], 0, 0);
                Racer_StartModelEffect(self->racers[1]);
            } else {
                Racer_ClearFlags(self->racers[0], 0x20000000);
                Racer_SetIntroPose(self->racers[0], 0, 0);
                Racer_StartModelEffect(self->racers[0]);
            }
            VIEW(self)->captureAlpha = 255;
            SceneManager_SetCaptureDraw(g_sceneManager, 1, VIEW(self)->captureAlpha);
        } else if (self->timer < 120 && self->timer > 60) {
            /* Fade the old picture out from frame 120 to 60. */
            VIEW(self)->captureAlpha = (s32)(255.0f * ((self->timer - 60.0f) / 60.0f));
            SceneManager_SetCaptureDraw(g_sceneManager, 1, VIEW(self)->captureAlpha);
        } else if (self->timer == 0) {
            finished = 1;
            SceneManager_SetCaptureDraw(g_sceneManager, 0, VIEW(self)->captureAlpha);
        } else if (self->timer < 0) {
            finished = 1;
            self->timer = 0;
        }
    } else if (self->timer <= 0) {
        self->timer = 0;
        finished = 1;
        if (self->introStep == 1) {
            Racer_SetIntroPose(self->racers[1], 0, 0);
            Racer_StopModelEffect(self->racers[1]);
        } else {
            Racer_SetIntroPose(self->racers[0], 0, 0);
            Racer_StopModelEffect(self->racers[0]);
        }
    }
    /* Move the camera of the opponent shown now. */
    if (self->timer >= 0) {
        f32 frame = 180.0f - self->timer;
        RaceVec3 pos;
        f32 angle;

        if (self->introStep == 1) {
            Stage_GetGridPosition(self->stage, 0, &pos, &angle);
        } else {
            Stage_GetGridPosition(self->stage, 1, &pos, &angle);
        }
        RaceManager_UpdateIntroCamera(self, frame, angle);
    }
    if (finished) {
        if (self->introStep == 1) {
            RaceVec3 pos;
            f32 angle;


            /* Step 1 is over: hide racer 1 (0x10000000) and show racer 0. */
            self->introStep = 2;
            Racer_SetFlags(self->racers[1], 0x10000000);
            if (self->setup->subMode == 1) {
                Racer_SetFlags(self->racers[0], 0x20000000);
                RaceManager_SetIntroRiderAnim(self, self->setup->racers[0].characterId);
                Racer_SetIntroPose(self->racers[0], 1, 0);
            } else {
                Racer_SetIntroPose(self->racers[0], 1, 1);
            }
            Stage_GetGridPosition(self->stage, 1, &pos, &angle);
            /* Each character has his own camera movement. */
            SelectIntroCamera(self, self->setup->racers[0].characterId, angle);
            Racer_ClearFlags(self->racers[0], 0x10000000);
            ShowRankingHud(self);
            self->timer = 180;
        /* Step 2: wait until the rider has finished speaking, then fade out for 10 frames. */
        } else if (self->introStep == 2) {
            if (!RaceVoice_IsFrontVoicePlaying(self->voice)) {
                self->introStep = 6;
                StartFade(self, 0, 10);
            }
        } else if (self->fadeLength <= self->fadeFrame) {
            /* Faded out: put everything at the start and hold the racers. */
            Stage_ApplySceneAnim(self->stage);
            RaceManager_ResetRace(self);
            for (i = 0; i < self->racerCount; i++) {
                Racer_Lock(self->racers[i]);
                if (self->setup->subMode == 1) {
                    Racer_ReattachAnims(self->racers[i]);
                }
            }
            /* State 4 = wait for the music and the fade. */
            self->state = 4;
            SoundManager_Stop(gSoundManager, &self->bgmHandle, 150);
            self->bgmHandle = 0;
            if (self->setup->bgmNo >= 0) {
                SoundManager_Prepare(gSoundManager, self->setup->bgmNo, &self->bgmHandle, 0, 0);
            }
            if (self->setup->mode != 4) {
                RaceVoice_PrepareLine(self->voice, 98);
            }
            RaceManager_SetupViewports(self);
            /* Both racers are fully visible again. */
            Racer_ClearFlags(self->racers[0], 0x30000000);
            Racer_ClearFlags(self->racers[1], 0x30000000);
            RaceRankingHud_Command(self->hud->part78, 0);
            Stage_SetLensFlareEnabled(self->stage, 1);
        }
    }
    RaceHud_Update(self->hud);
}
