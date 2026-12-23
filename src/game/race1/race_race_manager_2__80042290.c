/* game/race1/race_race_manager_2__80042290.c: RaceManager_UpdateResultMenu. Belongs to game/race1/race_race_manager_2.c, kept apart because its declarations differ from its neighbours'. */
/* 80042290 size 0x280 tested: result menu after the race: replay, restart, leave | live: off: Replay pressed, stays in state 9; normal 9,14,4,5 */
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
typedef struct ResultHudView { u8 unk0[0x77C]; s32 choice; } ResultHudView; /* 0x77C, -1 while open */
typedef struct SaveSlotView {
    u8 unk0[0x920];
    s16 cupPoints[4][8]; /* 0x920 [cup][racer] */
    s16 cupResult[4][5]; /* 0x960 [cup][race] */
} SaveSlotView;
extern void *gGameData;
extern void *gSoundManager;
void Racer_SetFlags(void *racer, u32 flags);
void Racer_StopSounds(void *racer);
void SoundManager_StopCategory(void *manager, s32 category, s32 frames);
s32 RaceResultHud_IsFinished(void *hud);
SaveSlotView *GameData_GetActiveSlot(void *gameData);
s32 GameData_GetGrandPrix(void *gameData);
s32 GameData_GetGrandPrixProgress(void *gameData);
void RaceManager_BeginReplayFade(RaceManager *self, s32 frames);
void RaceManager_BeginFinishFade(RaceManager *self);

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

static inline void BeginRetryFade(RaceManager *self) {
    s32 i;

    for (i = 0; i < self->racerCount; i++) {
        Racer_SetFlags(self->racers[i], 4);
        Racer_StopSounds(self->racers[i]);
    }
    SoundManager_StopCategory(gSoundManager, 2, 10);
    SoundManager_StopCategory(gSoundManager, 4, 30);
    SoundManager_StopCategory(gSoundManager, 5, 10);
    StartFade(self, 0, 30);
    self->state = 14;
    self->voiceEnabled = 0;
    self->nextState = 16;
}

/* Carries out what was chosen in the menu after a race: 0 replay, 2 race again, 3 change the rules, anything
 * else but -1 (nothing chosen) leave. */
void RaceManager_UpdateResultMenu(RaceManager *self) {
    ResultHudView *hud = (ResultHudView *)self->hud->result;

    if (!RaceResultHud_IsFinished(hud)) {
        return;
    }
    /* Replay. In a Grand Prix the points and the place are stored before it starts. */
    if (hud->choice == 0) {
        if (((s32 *)self->setup)[8] == 1) {
            SaveSlotView *slot = GameData_GetActiveSlot(gGameData);
            s32 cup = GameData_GetGrandPrix(gGameData);
            s32 race = GameData_GetGrandPrixProgress(gGameData);
            s32 i;

            for (i = 0; i < self->racerCount; i++) {
                slot->cupPoints[cup][i] += self->points[i];
            }
            slot->cupResult[cup][race] = *(s32 *)self->unk11C;
        }
        RaceManager_BeginReplayFade(self, 30);
    /* Race again. */
    } else if (hud->choice == 2) {
        BeginRetryFade(self);
    /* Back to the settings of the race (result 2). */
    } else if (hud->choice == 3) {
        self->result = 2;
        RaceManager_BeginFinishFade(self);
    /* Leave the race; a Grand Prix stores its points here as well. */
    } else if (hud->choice != -1) {
        if (((s32 *)self->setup)[8] == 1) {
            SaveSlotView *slot = GameData_GetActiveSlot(gGameData);
            s32 cup = GameData_GetGrandPrix(gGameData);
            s32 race = GameData_GetGrandPrixProgress(gGameData);
            s32 i;

            for (i = 0; i < self->racerCount; i++) {
                slot->cupPoints[cup][i] += self->points[i];
            }
            slot->cupResult[cup][race] = *(s32 *)self->unk11C;
        }
        self->result = 0;
        RaceManager_BeginFinishFade(self);
    }
}
