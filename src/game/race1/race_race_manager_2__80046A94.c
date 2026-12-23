/* game/race1/race_race_manager_2__80046A94.c: RaceManager_StartRace. Belongs to game/race1/race_race_manager_2.c, kept apart because its declarations differ from its neighbours'. */
/* 80046A94 size 0x518 tested: enters the race state, starts music and recorder | live: off: stays black in state 14 */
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
typedef struct SaveSlotTimes {
    u8 unk0[0x8A8];
    u32 bestTotalTime[13]; /* 0x8A8 [stage] */
    u32 bestLapTime[13];   /* 0x8DC [stage] */
} SaveSlotTimes;
extern void *gSoundManager;
extern void *gGameData;
void SoundManager_Stop(void *manager, void *handle, s32 frames);
void SoundManager_Prepare(void *manager, s32 sound, void *handle, s32 a, s32 b);
void Racer_Lock(void *racer);
void Racer_Unlock(void *racer);
void Racer_ClearFlags(void *racer, u32 flags);
void Racer_DrawCard(void *racer, s32 normalDraw, s32 instant, s32 useBonus);
void RaceVoice_PrepareLine(void *voice, s32 line);
void RaceRankingHud_Command(void *hud, s32 command);
void RacerStatusHud_SetVisible(void *hud, s32 racerNo, s32 value);
void RaceTimeHud_SetState(void *hud, s32 state);
void RaceTimeHud_SetFastestLap(void *hud, f32 time);
void RaceTimeHud_SetFastestTotal(void *hud, f32 time);
SaveSlotTimes *GameData_GetActiveSlot(void *gameData);
void RaceManager_SetupTutorialStep(RaceManager *self);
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

static inline void LockRacers(RaceManager *self) {
    s32 i;

    for (i = 0; i < self->racerCount; i++) {
        Racer_Lock(self->racers[i]);
    }
}

static inline void BeginCountdown(RaceManager *self) {
    if (!self->fading) {
        StartFade(self, 0, 10);
    }
    PrepareBgm(self);
}

/* Starts the race for the current mode, after the intro or for a restart. */
void RaceManager_StartRace(RaceManager *self) {
    s32 i;

    if (self->setup->mode == 2) {
        RaceManager_SetupTutorialStep(self);
        LockRacers(self);
        RacerStatusHud_SetVisible(self->hud->racerStatus, 0, 0);
    } else if (self->setup->mode == 3) {
        SaveSlotTimes *slot;
        void *timeHud;

        BeginCountdown(self);
        RacerStatusHud_SetVisible(self->hud->racerStatus, 0, 0);
        timeHud = self->hud->part7C;
        RaceTimeHud_SetState(timeHud, 1);
        slot = GameData_GetActiveSlot(gGameData);
        self->bestLapTime = slot->bestLapTime[self->setup->stageNo];
        self->bestTotalTime = slot->bestTotalTime[self->setup->stageNo];
        RaceTimeHud_SetFastestLap(timeHud, (u32)self->bestLapTime);
        RaceTimeHud_SetFastestTotal(timeHud, (u32)self->bestTotalTime);
        for (i = 0; i < self->racerCount; i++) {
            Racer_ClearFlags(self->racers[i], 0x10000000);
        }
        LockRacers(self);
    } else if (self->setup->mode == 4) {
        StartFade(self, 1, 10);
        self->state = 6;
        for (i = 0; i < self->racerCount; i++) {
            Racer_DrawCard(self->racers[i], 0, 1, 0);
            Racer_Unlock(self->racers[i]);
        }
        RaceManager_SetupViewports(self);
    } else {
        if (self->setup->subMode == 2) {
            BeginCountdown(self);
            RaceManager_SetupViewports(self);
            for (i = 0; i < self->racerCount; i++) {
                Racer_ClearFlags(self->racers[i], 0x30000000);
            }
            RaceRankingHud_Command(self->hud->part78, 0);
        } else {
            BeginCountdown(self);
            RaceManager_SetupViewports(self);
            Racer_ClearFlags(self->racers[0], 0x30000000);
            Racer_ClearFlags(self->racers[1], 0x30000000);
            RaceRankingHud_Command(self->hud->part78, 0);
        }
        LockRacers(self);
    }
}
