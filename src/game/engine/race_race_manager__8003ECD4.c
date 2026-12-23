/* game/engine/race_race_manager__8003ECD4.c: RaceManager_UpdatePaused. Belongs to game/engine/race_race_manager.c, kept apart because its declarations differ from its neighbours'. */
/* 8003ECD4 size 0x608 proven: pause menu processing */
#include "wb/engine.h"

#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
extern void *g_padManager;
extern void *g_sceneManager;
s32 Pad_IsTrigAny(void *padManager, u32 buttons);
void *SceneManager_GetLayer(void *sceneManager, s32 layer);
void SceneManager_SetFadeEnabled(void *sceneManager, s32 enabled);
void SceneManager_SetFadeColor(void *sceneManager, u8 red, u8 green, u8 blue, u8 alpha);
typedef struct ErrorTask ErrorTask;
typedef struct System { u8 unk0; u8 paused; } System;
typedef struct SceneManagerView { u8 unk0[0x33]; u8 updateScenes; } SceneManagerView;
typedef struct FontMgr { u8 unk0[0x43808]; u8 visible; } FontMgr;
typedef struct PauseHud {
    u8 unk0[0xE0];
    s32 state;      /* 0xE0, 5 = choice made */
    u8 unkE4[0x10];
    s32 choice;     /* 0xF4 */
} PauseHud;
typedef struct RaceHudView { u8 unk0[0x90]; PauseHud *pause; } RaceHudView;
typedef struct RacerSetupView { s32 padNo; u8 unk4[4]; s32 control; u8 unkC[0x28]; } RacerSetupView;
typedef struct RaceSetupView {
    s32 mode;
    u8 unk4[0xC];
    s32 racerCount;           /* 0x10 */
    s32 stageId;
    s32 bgm;                  /* 0x18 */
    u8 unk1C[0x24];
    RacerSetupView racers[8]; /* 0x40 */
} RaceSetupView;
typedef struct PauseManagerView {
    u8 unk0[0xCC];
    s32 nextState;    /* 0xCC */
    u8 unkD0[0x34];
    s32 result;       /* 0x104 */
    u8 skipDraw;      /* 0x108 */
    u8 unk109[0xB];
    u8 camerasEnabled; /* 0x114 */
    u8 areaText;      /* 0x115 */
    u8 unk116[0x2EB];
    u8 unk401;        /* 0x401 */
    u8 unk402[6];
    u8 unk408;        /* 0x408 */
} PauseManagerView;
typedef struct DebugMenuView { u8 unk0[0x14]; u8 areaText; } DebugMenuView;
#define VIEW(self) ((PauseManagerView *)(self))
#define SETUP(self) ((RaceSetupView *)(self)->setup)

extern void *gSoundManager;
extern ErrorTask *gDVDErrTask;
extern System *g_system;
extern FontMgr *gFontMgr;
void RaceManager_CheckPause(RaceManager *self, s32 a, s32 b);
void SoundManager_PauseAll(void *manager);
void SoundManager_ResumeAll(void *manager, s32 category);
void SoundManager_StopCategory(void *manager, s32 category, s32 frames);
void SoundManager_Stop(void *manager, s32 *handle, s32 frames);
void SoundManager_Prepare(void *manager, s32 sound, s32 *handle, s32 a, s32 b);
s32 CDVDErrTask_IsError(ErrorTask *task);
void RaceHud_Update(void *hud);
void RaceManager_BeginFinishFade(RaceManager *self);
void RaceManager_ResetRace(RaceManager *self);
void RaceManager_SetupViewports(RaceManager *self);
s32 Pad_IsHold(void *manager, s32 padNo, u32 buttons);
void SceneLayer_SetFlags(void *layer, u32 flags);
void Racer_SetFlags(Racer *racer, u32 flags);
void Racer_StopSounds(Racer *racer);
void Racer_Lock(Racer *racer);
void Racer_DrawCard(Racer *racer, s32 normalDraw, s32 instant, s32 useBonus);
void Racer_LockLookBack(Racer *racer);
void Racer_SetReplay(Racer *racer, s32 a);
s32 DebugMenu_Update(void *menu);
void *DebugMenu_dtor(void *menu, s32 destroy);
void ReplayRecorder_MarkEnd(void *recorder);
void RaceVoice_PrepareLine(void *voice, s32 line);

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

static inline void SetScenesRunning(s32 running) {
    ((SceneManagerView *)g_sceneManager)->updateScenes = running;
}

static inline void CloseDebugMenu(RaceManager *self) {
    if (self->debugMenu != NULL) {
        DebugMenu_dtor(self->debugMenu, 1);
        self->debugMenu = NULL;
    }
    g_system->paused = 0;
    SetScenesRunning(1);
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
    self->soundEnabled = 0;
    VIEW(self)->nextState = 16;
}

/* Runs the race while it is paused: opens the pause, holds the sounds, and carries out what was chosen in the
 * pause menu or the debug menu. Returns 1. */
s32 RaceManager_UpdatePaused(RaceManager *self) {
    /* State 6 = race. The first check looks for a new pause request. */
    if (self->state == 6) {
        RaceManager_CheckPause(self, 0, 1);
    }
    if (!self->pausedSound) {
        SoundManager_PauseAll(gSoundManager);
        self->pausedSound = 1;
    }
    /* State 7 = pause menu. In any other state, or with a disc error, everything is only stopped. */
    if (self->state != 7 || CDVDErrTask_IsError(gDVDErrTask)) {
        if (!self->paused) {
            self->paused = 1;
            SetScenesRunning(0);
        }
        return 1;
    }
    if (self->debugMenu == NULL) {
        PauseHud *pause;

        RaceHud_Update(self->hud);
        pause = ((RaceHudView *)self->hud)->pause;
        /* The menu has closed and the choice is known. */
        if (pause->state == 5) {
            s32 resume = 0;
            s32 retry = 0;
            s32 choice = pause->choice;

            /* unkFC = a replay is running; its menu has other entries. */
            if (self->unkFC) {
                switch (choice) {
                case 0:
                    resume = 1;
                    break;
                case 1:
                    /* result says what comes after the race has been left. */
                    VIEW(self)->result = 0;
                    resume = 1;
                    RaceManager_BeginFinishFade(self);
                    break;
                case 2:
                    retry = 1;
                    resume = 1;
                    break;
                case 3:
                    VIEW(self)->result = 2;
                    resume = 1;
                    RaceManager_BeginFinishFade(self);
                    break;
                case 4:
                    VIEW(self)->result = 0;
                    resume = 1;
                    RaceManager_BeginFinishFade(self);
                    break;
                }
            /* Menu during a race: 0 back, 1 restart, 3 leave. */
            } else {
                switch (choice) {
                case 0:
                    resume = 1;
                    break;
                case 1:
                    resume = 1;
                    retry = 1;
                    break;
                case 2:
                    break;
                case 3:
                    resume = 1;
                    VIEW(self)->result = 1;
                    RaceManager_BeginFinishFade(self);
                    break;
                }
            }
            /* Go on: start the scenes and sounds again. */
            if (resume) {
                g_system->paused = 0;
                if (!self->unk31A[0]) {
                    self->paused = 0;
                    SetScenesRunning(1);
                }
                SoundManager_ResumeAll(gSoundManager, 0);
                self->pausedSound = 0;
                if (!self->unkFC) {
                    /* The B button (0x400) may still be held from the menu, so looking back stays locked for that player. */
                    s32 i;

                    for (i = 0; i < self->humanCount; i++) {
                        if (Pad_IsHold(g_padManager, SETUP(self)->racers[i].padNo, 0x400)) {
                            Racer_LockLookBack(self->racers[i]);
                        }
                    }
                }
                self->state = self->prevState;
                if (VIEW(self)->unk401) {
                    SceneLayer_SetFlags(SceneManager_GetLayer(g_sceneManager, 18), 0x20);
                    gFontMgr->visible = 0;
                }
            }
            /* Restart: fade out first. */
            if (retry) {
                BeginRetryFade(self);
            }
        }
    } else if (self->debugMenu != NULL) {
        /* Debug menu: 1 continue, 2 leave the race, 3 run the race again as a replay. */
        s32 choice = DebugMenu_Update(self->debugMenu);

        if (choice == 1) {
            CloseDebugMenu(self);
            VIEW(self)->unk408 = 1;
            self->state = self->prevState;
        } else if (choice == 2) {
            CloseDebugMenu(self);
            RaceManager_BeginFinishFade(self);
            VIEW(self)->result = 3;
        } else if (choice == 3) {
            CloseDebugMenu(self);
            VIEW(self)->unk408 = 1;
            if (!self->unkFC) {
                ReplayRecorder_MarkEnd(self->object40);
                self->unkFC = 1;
            }
            /* Put the race back to its start. */
            RaceManager_ResetRace(self);
            /* Mode 4 starts at once; every racer gets a card. */
            if (self->setup->mode == 4) {
                s32 i;

                self->state = 6;
                for (i = 0; i < self->racerCount; i++) {
                    Racer_DrawCard(self->racers[i], 0, 1, 0);
                }
                RaceManager_SetupViewports(self);
            } else {
                s32 i;

                for (i = 0; i < self->racerCount; i++) {
                    Racer_Lock(self->racers[i]);
                }
                /* Other modes start again with the wait for music and fade. */
                self->state = 4;
                StartFade(self, 0, 2);
                SoundManager_Stop(gSoundManager, &self->bgmHandle, 150);
                self->bgmHandle = 0;
                if (SETUP(self)->bgm >= 0) {
                    SoundManager_Prepare(gSoundManager, SETUP(self)->bgm, &self->bgmHandle, 0, 0);
                }
                if (self->setup->mode != 4) {
                    RaceVoice_PrepareLine(self->telop, 98);
                }
            }
            {
                s32 i;

                for (i = 0; i < SETUP(self)->racerCount; i++) {
                    /* Riders steered by a pad now get their input from the recording. */
                    if (SETUP(self)->racers[i].control == 0) {
                        Racer_SetReplay(self->racers[i], 1);
                    }
                }
            }
            VIEW(self)->skipDraw = 1;
        }
        if (self->debugMenu != NULL) {
            VIEW(self)->areaText = ((DebugMenuView *)self->debugMenu)->areaText;
        }
    }
    VIEW(self)->camerasEnabled = 0;
    return 1;
}
