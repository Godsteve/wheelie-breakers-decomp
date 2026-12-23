/* game/race1/race_race_manager_2__800436C0.c: RaceManager_UpdateFadeOut. Belongs to game/race1/race_race_manager_2.c, kept apart because its declarations differ from its neighbours'. */
/* 800436C0 size 0x548 tested: state 0xE handler, jumps to the state in +0xCC | live: off: Replay pressed, stays in state 14; normal 14,4,5 */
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
typedef struct FadeOutView {
    u8 unk0[0x108];
    u8 skipDraw;         /* 0x108 */
    u8 unk109[0x307];
    u8 updateHalf;       /* 0x410, debug: only every other racer moves */
    u8 updateOddHalf;    /* 0x411 */
} FadeOutView;
typedef struct RaceVoiceView { u8 unk0[0x1E6]; u8 replay; } RaceVoiceView;
typedef struct RacerSetupView { u8 unk0[0x1C]; s32 control; u8 unk20[0x14]; } RacerSetupView;
typedef struct RaceSetupView { s32 mode; u8 unk4[0xC]; s32 racerCount; u8 unk14[0x18]; RacerSetupView racers[8]; } RaceSetupView;
typedef struct RaceHudParts { /* visibility words of the HUD parts */
    void *unk0;
    struct { u8 unk0[0x478]; s32 visible; } *card[4];    /* 0x4 */
    struct { u8 unk0[0xC0]; s32 visible; } *place[4];    /* 0x14 */
    struct { u8 unk0[0x110]; s32 visible; } *lap[4];     /* 0x24 */
    struct { u8 unk0[0xAC]; s32 visible; } *monster[4];  /* 0x34 */
    struct { u8 unk0[0x118]; s32 visible; } *notice[4];  /* 0x44 */
    struct { u8 unk0[0x4C]; s32 visible; } *deck[4];     /* 0x54 */
    struct { u8 unk0[0x24]; s32 visible; } *status[4];   /* 0x64 */
    u8 unk74[0x10];
    void *replay;                                        /* 0x84 */
    void *racerStatus;                                   /* 0x88 */
    struct { u8 unk0[0xCC]; s32 visible; } *part8C;      /* 0x8C */
    void *pause;                                         /* 0x90 */
    void *result;
    struct { u8 unk0[0x68]; s32 visible; } *message;     /* 0x98 */
} RaceHudParts;
#define VIEW(self) ((FadeOutView *)(self))
#define SETUP(self) ((RaceSetupView *)(self)->setup)
#define HUD(self) ((RaceHudParts *)(self)->hud)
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
void SoundManager_StopAll(void *manager);
void SoundManager_ClearLoopSounds(void *manager);
void SoundManager_ClearSoundAreas(void *manager);
void SoundManager_ResetEngineSounds(void *manager);
void SoundManager_SetListenerCount(void *manager, s32 count);
void SoundManager_SetSoundAreaListenerCount(void *manager, s32 count);
void ReplayRecorder_NewSeed(void *recorder);
void Racer_Unlock(void *racer);
void Racer_SetAutoDrive(void *racer, s32 enabled);
void Racer_DrawCard(void *racer, s32 normalDraw, s32 instant, s32 useBonus);
void Racer_SetReplay(void *racer, s32 a);
void RaceCamera_Update(void *camera);
void RaceCamera_RequestMode(void *camera, s32 mode);
void RaceCamera_SetTarget(void *camera, void *racer);
void RaceCamera_SetReplayAutoZoom(void *camera, s32 a);
void RaceCamera_ResetReplayBox(void *camera);
void RacerStatusHud_SetVisible(void *hud, s32 racerNo, s32 value);
void RaceReplayHud_SetVisible(void *hud, s32 visible);
void CRacePauseMenu_SetType(void *menu, s32 type);
void RaceManager_StartRace(RaceManager *self);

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

static inline void ResetSounds(void) {
    SoundManager_StopAll(gSoundManager);
    SoundManager_ClearLoopSounds(gSoundManager);
    SoundManager_ClearSoundAreas(gSoundManager);
    SoundManager_ResetEngineSounds(gSoundManager);
}

/* Fade to black, then the end of the race (15), a restart (16) or the replay (17). */
void RaceManager_UpdateFadeOut(RaceManager *self) {
    s32 i;

    RaceCollision_Clear(self->collision);
    for (i = 0; i < self->racerCount; i++) {
        s32 move = 1;

        if (VIEW(self)->updateHalf) {
            if (VIEW(self)->updateOddHalf) {
                if (i % 2 != 0) {
                    move = 0;
                }
            } else {
                if (i % 2 == 0) {
                    move = 0;
                }
            }
        }
        Racer_Update(self->racers[i], self->collision, 0, move);
    }
    RaceCollision_Resolve(self->collision);
    for (i = 0; i < self->cameraCount; i++) {
        RaceCamera_Update(self->cameras[i]);
    }
    if (self->fadeLength > self->fadeFrame) {
        return;
    }
    self->voiceEnabled = 1;
    switch (self->nextState) {
    case 15:
        self->replayMode = 0;
        self->state = 15;
        break;
    case 16:
        self->replayMode = 0;
        ResetSounds();
        ReplayRecorder_NewSeed(self->recorder);
        ((RaceVoiceView *)self->voice)->replay = 0;
        self->cameraCount = *(s32 *)self->unkD8;
        RaceManager_SetupViewports(self);
        RaceManager_ResetRace(self);
        RaceManager_StartRace(self);
        for (i = 0; i < SETUP(self)->racerCount; i++) {
            if (SETUP(self)->racers[i].control == 0) {
                if (SETUP(self)->mode != 4) {
                    Racer_Lock(self->racers[i]);
                }
                Racer_SetAutoDrive(self->racers[i], 0);
                Racer_SetReplay(self->racers[i], 0);
            }
        }
        VIEW(self)->skipDraw = 1;
        for (i = 0; i < self->humanCount; i++) {
            RaceCamera_RequestMode(self->cameras[i], 0);
            RaceCamera_SetTarget(self->cameras[i], self->racers[i]);
        }
        SoundManager_SetListenerCount(gSoundManager, self->cameraCount);
        SoundManager_SetSoundAreaListenerCount(gSoundManager, self->cameraCount);
        break;
    case 17:
        self->replayMode = 1;
        ResetSounds();
        self->replayMode = 1;
        RaceManager_ResetRace(self);
        for (i = 0; i < self->racerCount; i++) {
            Racer_Lock(self->racers[i]);
        }
        if (self->setup->mode == 4) {
            StartFade(self, 1, 10);
            self->state = 6;
            for (i = 0; i < self->racerCount; i++) {
                Racer_DrawCard(self->racers[i], 0, 1, 0);
                Racer_Unlock(self->racers[i]);
            }
        } else {
            PrepareBgm(self);
        }
        for (i = 0; i < SETUP(self)->racerCount; i++) {
            Racer_SetReplay(self->racers[i], 1);
            Racer_SetAutoDrive(self->racers[i], 0);
        }
        ((RaceVoiceView *)self->voice)->replay = 1;
        RaceCamera_RequestMode(self->cameras[0], 2);
        RaceCamera_SetReplayAutoZoom(self->cameras[0], 0);
        RaceCamera_ResetReplayBox(self->cameras[0]);
        RaceCamera_SetTarget(self->cameras[0], self->racers[0]);
        self->cameraCount = 1;
        RaceManager_SetupViewports(self);
        SoundManager_SetListenerCount(gSoundManager, 1);
        SoundManager_SetSoundAreaListenerCount(gSoundManager, 1);
        for (i = 0; i < self->humanCount; i++) {
            HUD(self)->card[i]->visible = 0;
            HUD(self)->lap[i]->visible = 0;
            HUD(self)->place[i]->visible = 0;
            HUD(self)->monster[i]->visible = 0;
            HUD(self)->deck[i]->visible = 0;
            HUD(self)->status[i]->visible = 0;
            HUD(self)->notice[i]->visible = 0;
            RacerStatusHud_SetVisible(HUD(self)->racerStatus, i, 0);
            HUD(self)->part8C->visible = 0;
            HUD(self)->message->visible = 0;
        }
        RaceReplayHud_SetVisible(HUD(self)->replay, 1);
        CRacePauseMenu_SetType(HUD(self)->pause, 1);
        break;
    }
}
