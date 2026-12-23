/* game/menu/save_save_load_task__8011A924.c: CSaveLoadTask_SetError. Belongs to game/menu/save_save_load_task.c, kept apart because its declarations differ from its neighbours'. */
/* 8011A924 size 0x2A4 proven: 9-case switch to error text 31.0.x, stops sound and input */
#include "wb/menu.h"

#pragma cplusplus on
extern "C" {
typedef struct SaveLoadTask {
    CLwTask base;
    u8 unk14[4];
    u8 done;
    u8 result;
    s32 mode;                   /* 0x1C 0 save when dirty, 1 save, 2 load, 3 create, 4 error */
    u8 isErrorShown;            /* 0x20 */
    u8 unk21[7];
    u8 unk28;
    u8 savedFontFlag;           /* 0x29 */
    u8 savedSceneFlag;          /* 0x2A */
} SaveLoadTask;

typedef struct PadErrTask {
    CLwTask base;
    void *file;
    CErrorWindow *window;       /* 0x18 */
} PadErrTask;

typedef struct HomeButton {
    u8 unk0[0x64];
    u8 isEnabled;
} HomeButton;

typedef struct FontMgr {
    u8 unk0[0x43808];
    u8 visible;              /* 0x43808 */
} FontMgr;

typedef struct SceneManager {
    u8 unk0[0x33];
    u8 isPaused;                /* 0x33 */
} SceneManager;

extern PadErrTask *gPadErrTask;
extern HomeButton *g_homeButton;
extern FontMgr *gFontMgr;
extern SceneManager *g_sceneManager;
extern void *gTextData;
extern void *gSoundManager;
extern void *g_system;
const char *TextData_GetText(void *self, s32 file, s32 group, s32 index);
void CErrorWindow_SetButtonCount(CErrorWindow *self, s32 count);
void CErrorWindow_SetButtonText(CErrorWindow *self, s32 button, const char *text);
void CErrorWindow_SetMessage(CErrorWindow *self, const char *text);
void System_SetExitDisabled(void *self, s32 disabled);
void SoundManager_StopAll(void *self);
void CPadErrTask_SetWatch(PadErrTask *self, s32 pad, s32 watch);

/* Opens the error window for a save error. For errors that set mode 4 there is no button and the game stops
 * here; the others give the player two buttons. */
void CSaveLoadTask_SetError(SaveLoadTask *self, s32 error) {
    CErrorWindow *window;
    void *textData;
    s32 group;
    s32 text;
    s32 isExitDisabled = 0;
    s32 canRetry = 0;

    /* choose the message; isExitDisabled also blocks leaving the game and the HOME Menu */
    switch (error) {
    case 0:
        break;
    case 1:
        group = 0;
        text = 0x13A0;
        break;
    case 2:
        self->mode = 4;
        group = 0;
        text = 0x139E;
        break;
    case 3:
        self->mode = 4;
        group = 0;
        text = 0x139F;
        break;
    case 4:
        self->mode = 4;
        isExitDisabled = 1;
        group = 0;
        text = 0x13A1;
        break;
    case 6:
        self->mode = 4;
        group = 0;
        text = 0x13A4;
        break;
    case 5:
        self->mode = 4;
        group = 0;
        text = 0x1F11;
        isExitDisabled = 1;
        break;
    case 7:
        group = 0;
        text = 0x139C;
        canRetry = 1;
        break;
    case 8:
        group = 0;
        text = 0x139D;
        canRetry = 1;
        break;
    }

    textData = gTextData;
    window = gPadErrTask->window;
    /* no way on: silence the game and stop checking the controllers */
    if (self->mode == 4) {
        CErrorWindow_SetButtonCount(window, 0);
        CErrorWindow_SetMessage(window, TextData_GetText(textData, 0x1F, group, text));
        System_SetExitDisabled(g_system, isExitDisabled);
        if (isExitDisabled) {
            g_homeButton->isEnabled = 0;
        }
        SoundManager_StopAll(gSoundManager);
        for (s32 i = 0; i < 4; i++) {
            CPadErrTask_SetWatch(gPadErrTask, i, 0);
        }
    } else {
        /* make sure the text and the window are visible, and keep the old flags */
        self->savedFontFlag = gFontMgr->visible;
        gFontMgr->visible = 1;
        self->savedSceneFlag = g_sceneManager->isPaused;
        g_sceneManager->isPaused = 1;
        /* button texts for a file that can be deleted */
        if (canRetry) {
            CErrorWindow_SetButtonCount(window, 2);
            CErrorWindow_SetButtonText(window, 0, TextData_GetText(textData, 0x1F, 1, 0x139C));
            CErrorWindow_SetButtonText(window, 1, TextData_GetText(textData, 0x1F, 2, 0x139C));
            CErrorWindow_SetMessage(window, TextData_GetText(textData, 0x1F, 0, text));
        } else {
            CErrorWindow_SetButtonCount(window, 2);
            CErrorWindow_SetButtonText(window, 0, TextData_GetText(textData, 0x1F, 1, 0x13A0));
            CErrorWindow_SetButtonText(window, 1, TextData_GetText(textData, 0x1F, 2, 0x13A0));
            CErrorWindow_SetMessage(window, TextData_GetText(textData, 0x1F, 0, 0x13A0));
        }
    }
    self->isErrorShown = 1;
}
}
#pragma cplusplus reset
