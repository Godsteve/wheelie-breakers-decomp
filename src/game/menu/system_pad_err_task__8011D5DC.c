/* game/menu/system_pad_err_task__8011D5DC.c: CPadErrTask_CheckPads. Belongs to game/menu/system_pad_err_task.c, kept apart because its declarations differ from its neighbours'. */
/* 8011D5DC size 0x230 proven: connection, extension and Nunchuk checks, error texts 31.0.x */
#include "wb/menu.h"

#pragma cplusplus on
extern "C" {
typedef struct PadErrTask {
    CLwTask base;
    void *file;
    CErrorWindow *window;       /* 0x18 */
    u8 savedFade;               /* 0x1C */
    u8 savedPause;              /* 0x1D */
    s32 errorKind;              /* 0x20: 1 lost connection, 3 wrong extension */
    u8 isShown;                 /* 0x24 */
    u8 watch[4];                /* 0x25 */
    u8 needConnect[4];
    u8 needExtension[4];
    u8 needAnyExtension[4];     /* 0x31 */
} PadErrTask;

extern void *gDVDErrTask;
extern void *gTextData;
extern void *g_padManager;
extern u8 *g_sceneManager;
extern u8 *g_system;
s32 CDVDErrTask_IsError(void *task);
const char *TextData_GetText(void *textData, s32 file, s32 group, s32 id);
void CErrorWindow_SetButtonCount(CErrorWindow *window, s32 count);
void CErrorWindow_SetMessage(CErrorWindow *window, const char *text);
void SceneManager_SetFadeEnabled(void *manager, s32 enabled);
s32 Pad_IsConnected(void *pads, s32 pad);
s32 Pad_IsJustConnected(void *pads, s32 pad);
s32 Pad_HasExtension(void *pads, s32 pad);
s32 Pad_HasNunchuk(void *pads, s32 pad);
s32 Pad_HasClassic(void *pads, s32 pad);

/* Checks the watched controllers and opens or closes the error message. errorKind 1 means the Wii Remote is not
 * connected, 3 means that a usable extension (Nunchuk or Classic Controller) is missing. */
void CPadErrTask_CheckPads(PadErrTask *self) {
    void *pads[1];
    s32 hasError;

    /* a disc error is more important */
    if (CDVDErrTask_IsError(gDVDErrTask)) {
        self->errorKind = 0;
        return;
    }
    pads[0] = g_padManager;
    hasError = 0;
    for (s32 pad = 0; pad < 4; pad++) {
        if (self->watch[pad]) {
            /* no Wii Remote */
            if (!Pad_IsConnected(pads[0], pad)) {
                if (self->needConnect[pad]) {
                    self->errorKind = 1;
                    CErrorWindow_SetButtonCount(self->window, 0);
                    CErrorWindow_SetMessage(self->window, TextData_GetText(gTextData, 0x1F, 0, 0x1399));
                    hasError = 1;
                    break;
                }
            } else if (!Pad_IsJustConnected(pads[0], pad)) {
                /* something is plugged in, but it is neither a Nunchuk nor a Classic Controller */
                if (Pad_HasExtension(pads[0], pad)) {
                    if (!Pad_HasNunchuk(pads[0], pad) && !Pad_HasClassic(pads[0], pad) && self->needExtension[pad]) {
                        self->errorKind = 3;
                        CErrorWindow_SetButtonCount(self->window, 0);
                        CErrorWindow_SetMessage(self->window, TextData_GetText(gTextData, 0x1F, 0, 0x1F05));
                        hasError = 1;
                        break;
                    }
                /* nothing is plugged in */
                } else if (self->needAnyExtension[pad]) {
                    self->errorKind = 3;
                    CErrorWindow_SetButtonCount(self->window, 0);
                    CErrorWindow_SetMessage(self->window, TextData_GetText(gTextData, 0x1F, 0, 0x1390));
                    hasError = 1;
                    break;
                }
            }
        }
    }
    if (hasError) {
        /* first frame of the error: stop the game and remember the old settings */
        if (!self->isShown) {
            self->isShown = 1;
            g_system[2] = 1;
            self->savedFade = g_sceneManager[0x32];
            SceneManager_SetFadeEnabled(g_sceneManager, 0);
            self->savedPause = g_system[1];
            g_system[1] = 1;
        }
    /* the error is over: put the old settings back */
    } else if (self->isShown) {
        SceneManager_SetFadeEnabled(g_sceneManager, self->savedFade);
        self->isShown = 0;
        g_system[2] = 0;
        g_system[1] = self->savedPause;
    }
}

}
#pragma cplusplus reset
