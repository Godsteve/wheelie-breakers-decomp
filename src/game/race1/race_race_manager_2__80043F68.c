/* game/race1/race_race_manager_2__80043F68.c: RaceManager_CheckPause. Belongs to game/race1/race_race_manager_2.c, kept apart because its declarations differ from its neighbours'. */
/* 80043F68 size 0x1E4 tested: pause button test, stores state in +0xD0, sound 0x4FE | live: off: + leaves state 6; on: + gives state 7 */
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
typedef struct System { u8 unk0; u8 paused; u8 checkPads; } System;
typedef struct SceneManagerView { u8 unk0[0x33]; u8 updateScenes; } SceneManagerView;
typedef struct FontMgr { u8 unk0[0x43808]; u8 visible; } FontMgr;
typedef struct PauseMenuView { u8 unk0[0xDC]; s32 unkDC; } PauseMenuView;
typedef struct PadErrTask { u8 unk0[0x1D]; u8 unk1D; } PadErrTask;
typedef struct RacerSetupView { s32 padNo; u8 unk4[0x30]; } RacerSetupView;
typedef struct RaceSetupView { u8 unk0[0x40]; RacerSetupView racers[8]; } RaceSetupView;
typedef struct PauseManagerView {
    u8 unk0[0x318];
    u8 pausedSound; /* 0x318 */
    u8 paused;      /* 0x319 */
    u8 unk31A[0xE7];
    u8 unk401;      /* 0x401 */
} PauseManagerView;
#define VIEW(self) ((PauseManagerView *)(self))
extern void *gSoundManager;
extern System *g_system;
extern FontMgr *gFontMgr;
extern PadErrTask *gPadErrTask;
extern f32 lbl_803B2FA8;
s32 Pad_IsConnected(void *manager, s32 padNo);
s32 Pad_HasExtension(void *manager, s32 padNo);
s32 Pad_IsTrig(void *manager, s32 padNo, u32 buttons);
void SceneLayer_ClearFlags(void *layer, u32 flags);
void CRacePauseMenu_SetPadNo(void *menu, s32 padNo);
void CRacePauseMenu_SetState(void *menu, s32 selection, s32 state);
void SoundManager_PauseAll(void *manager);
void SoundManager_Play(void *manager, u32 sound, void *a, s32 b, s32 c, f32 volume, f32 pitch);

static inline void OpenPauseMenu(RaceManager *self, s32 padNo) {
    PauseMenuView *menu = (PauseMenuView *)self->hud->part90;

    CRacePauseMenu_SetPadNo(menu, padNo);
    CRacePauseMenu_SetState(menu, 0, 1);
    menu->unkDC = 1;
}

/* Looks for a reason to pause and opens the pause menu. checkButtons looks at the buttons, checkErrors at pads
 * that have lost their connection or their extension. */
void RaceManager_CheckPause(RaceManager *self, s32 checkButtons, s32 checkErrors) {
    s32 pause = 0;
    void *padManager = g_padManager;
    s32 padError = 0;
    s32 pausePad;
    PauseMenuView *menu;
    s32 i;

    /* A pad problem comes first; the buttons are then not looked at. */
    if (checkErrors && g_system->checkPads) {
        padError = 1;
    }
    for (i = 0; i < self->humanCount; i++) {
        s32 padNo = ((RaceSetupView *)self->setup)->racers[i].padNo;

        if (padError) {
            if (!Pad_IsConnected(padManager, padNo)) {
                pausePad = padNo;
                pause = 1;
            }
            if (!Pad_HasExtension(padManager, padNo)) {
                pausePad = padNo;
                pause = 1;
            }
        /* 0x10 = plus button; in a replay 0x800 (A) works too. */
        } else if (checkButtons && (Pad_IsTrig(padManager, padNo, 0x10) || (self->replayMode && Pad_IsTrig(padManager, padNo, 0x800)))) {
            pausePad = padNo;
            pause = 1;
        }
    }
    /* Not if the pause menu is open already (state 7). */
    if (pause && self->state != 7) {


        if (VIEW(self)->unk401) {
            SceneLayer_ClearFlags(SceneManager_GetLayer(g_sceneManager, 18), 0x20);
            gFontMgr->visible = 1;
        }
        g_system->paused = 1;
        VIEW(self)->paused = 1;
        /* Remember where to go on after the pause. */
        self->stateBeforePause = self->state;
        self->state = 7;
        /* Stop the animations, open the menu and hold all sounds. */
        ((SceneManagerView *)g_sceneManager)->updateScenes = 0;
        OpenPauseMenu(self, pausePad);
        SoundManager_PauseAll(gSoundManager);
        SoundManager_Play(gSoundManager, 0x4FE, 0, 0, 0, lbl_803B2FA8, 1.0f);
        VIEW(self)->pausedSound = 1;
        gPadErrTask->unk1D = 1;
    }
}
