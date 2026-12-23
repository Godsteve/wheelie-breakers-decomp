/* game/engine/system_home_button_part2.c  0x8002322C-0x80023628. File name and borders are suggestions; see docs/regions/engine.md. */
#include "wb/engine.h"


/* 8002322C size 0x3FC proven: HBMCalc, opens with the Home button, handles the choice */
#pragma push
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
/* parameters of the HOME Menu library, as in libs/ogws/include/homebuttonMiniLib/HBMTypes.h */
typedef struct HBMParam {
    void *layoutBuf; /* 0x00 */
    void *spkSeBuf; /* 0x04 */
    void *msgBuf; /* 0x08 */
    void *configBuf; /* 0x0C */
    void *mem; /* 0x10 */
    void *soundCallback; /* 0x14 */
    s32 backFlag; /* 0x18 */
    s32 region; /* 0x1C, language of the texts */
    s32 cursor; /* 0x20 */
    s32 messageFlag; /* 0x24 */
    u32 configBufSize; /* 0x28 */
    u32 memSize; /* 0x2C */
    f32 frameDelta; /* 0x30 */
    f32 adjustX; /* 0x34 */
    f32 adjustY; /* 0x38 */
    void *allocator; /* 0x3C */
} HBMParam;
typedef struct HomeButton {
    s32 state; /* 0x00, 0 loading, 1 waiting for the button, 2 open */
    File *layoutFile; /* 0x04 */
    File *messageFile; /* 0x08 */
    File *iconFile; /* 0x0C */
    File *soundFile; /* 0x10 */
    File *configFile; /* 0x14 */
    File *speakerFile; /* 0x18 */
    HBMParam param; /* 0x1C */
    void *soundMem; /* 0x5C */
    s32 padDataMode; /* 0x60, restored after closing */
    u8 enabled; /* 0x64 */
    u8 clearColor[3]; /* 0x65, restored after closing */
    u8 isBlackOut; /* 0x68 */
} HomeButton;
typedef struct PadManagerView {
    u8 unk0[0x26C];
    s32 dataMode; /* 0x26C */
    u8 unk270[0x4];
    void *homeButtonData; /* 0x274, HBMControllerData */
} PadManagerView;
extern PadManagerView *g_padManager;
extern CLwGraphics *g_graphics;
extern void *g_system;
void *operator_new_array(u32 size, s32 heap);
s32 File_IsLoaded(File *self);
void *File_GetData(File *self);
u32 File_GetSize(File *self);
s32 Pad_IsTrigRaw(PadManagerView *self, s32 pad, u32 buttons);
void Pad_SetDataMode(PadManagerView *self, s32 mode);
void Pad_StopMotor(PadManagerView *self, s32 pad);
void Pad_StopSpeaker(PadManagerView *self, s32 pad);
void CLwGraphics_GetClearColor(CLwGraphics *self, u8 *r, u8 *g, u8 *b);
void CLwGraphics_SetClearColor(CLwGraphics *self, u8 r, u8 g, u8 b);
void Sdy_PauseForHomeMenu(void);
void Sdy_ResumeAfterHomeMenu(void);
void System_RequestExit(void *self, s32 toMenu);
void HBMCreate(const HBMParam *param);
void HBMInit(void);
s32 HBMCalc(void *controllers);
void HBMDelete(void);
void HBMSetAdjustFlag(s32 on);
void HBMStartBlackOut(void);
s32 HBMGetSelectBtnNum(void);
void initialize__Q23EGG5VideoFPC15GXRenderModeObjPCPC15GXRenderModeObj(void *archive, void *mem, u32 size);
void HBMUpdateSound(void);
void HBMDeleteSound(void);
#define HOME_MENU_MEMORY 0x80000
#define HBM_SOUND_MEM_SIZE 0x18700

/* opens the HOME Menu, runs it and carries out the choice */
void HomeButton_Update(HomeButton *self) {
    switch (self->state) {
    case 0:
        if (File_IsLoaded(self->layoutFile) && File_IsLoaded(self->messageFile) && File_IsLoaded(self->iconFile)
            && File_IsLoaded(self->soundFile) && File_IsLoaded(self->configFile) && File_IsLoaded(self->speakerFile)) {
            self->param.layoutBuf = File_GetData(self->layoutFile);
            self->param.spkSeBuf = File_GetData(self->speakerFile);
            self->param.msgBuf = File_GetData(self->messageFile);
            self->param.configBuf = File_GetData(self->configFile);
            self->param.configBufSize = File_GetSize(self->configFile);
            self->param.soundCallback = NULL;
            self->param.backFlag = 1;
            self->param.cursor = 0;
            if (g_graphics->widescreen) {
                self->param.adjustX = 832.0f / 608.0f;
                self->param.adjustY = 1.0f;
            } else {
                self->param.adjustX = 1.0f;
                self->param.adjustY = 1.0f;
            }
            self->param.frameDelta = 1.0f;
            self->param.messageFlag = -1;
            self->param.mem = operator_new_array(HOME_MENU_MEMORY, 0);
            self->param.memSize = HOME_MENU_MEMORY;
            self->param.allocator = NULL;
            File_GetData(self->soundFile);
            self->soundMem = operator_new_array(HBM_SOUND_MEM_SIZE, 0);
            self->state = 1;
        }
        break;
    case 1: {
        PadManagerView *pads = g_padManager;
        s32 isPressed;
        s32 i;

        isPressed = 0;
        for (i = 0; i < 4; i++) {
            if (Pad_IsTrigRaw(pads, i, 0x8000) || Pad_IsTrigRaw(pads, i, 0x8000000)) {
                isPressed = 1;
                break;
            }
        }
        if (self->enabled && isPressed) {
            self->param.frameDelta = 1.0f;
            if (g_graphics->thirdRate) {
                self->param.frameDelta = 3.0f;
            } else if (g_graphics->halfRate) {
                self->param.frameDelta = 2.0f;
            }
            HBMCreate(&self->param);
            initialize__Q23EGG5VideoFPC15GXRenderModeObjPCPC15GXRenderModeObj(File_GetData(self->soundFile), self->soundMem, HBM_SOUND_MEM_SIZE);
            HBMInit();
            HBMSetAdjustFlag(1);
            self->state = 2;
            self->padDataMode = g_padManager->dataMode;
            Pad_SetDataMode(g_padManager, 2);
            CLwGraphics_GetClearColor(g_graphics, &self->clearColor[0], &self->clearColor[1], &self->clearColor[2]);
            CLwGraphics_SetClearColor(g_graphics, 0, 0, 0);
            Sdy_PauseForHomeMenu();
        }
        break;
    }
    case 2:
        HBMUpdateSound();
        if (!self->enabled && !self->isBlackOut) {
            HBMStartBlackOut();
            self->isBlackOut = 1;
            break;
        }
        if (HBMCalc(g_padManager->homeButtonData) >= 0) {
            s32 hasChoice;
            s32 choice;

            hasChoice = 0;
            choice = 0;
            switch (HBMGetSelectBtnNum()) {
            case 3:
                break;
            case 0: /* back to the game */
                choice = 1;
                hasChoice = 1;
                break;
            case 1: /* Wii Menu */
                choice = 3;
                hasChoice = 1;
                break;
            case 2: /* reset */
                choice = 2;
                hasChoice = 1;
                break;
            }
            if (hasChoice) {
                s32 isClosed;
                s32 i;

                HBMDelete();
                HBMDeleteSound();
                self->state = 1;
                Pad_SetDataMode(g_padManager, self->padDataMode);
                for (i = 0; i < 4; i++) {
                    Pad_StopMotor(g_padManager, i);
                    Pad_StopSpeaker(g_padManager, i);
                }
                CLwGraphics_SetClearColor(g_graphics, self->clearColor[0], self->clearColor[1], self->clearColor[2]);
                isClosed = 0;
                if (!self->isBlackOut) {
                    switch (choice) {
                    case 1:
                        isClosed = 1;
                        break;
                    case 2:
                        System_RequestExit(g_system, 0);
                        break;
                    case 3:
                        System_RequestExit(g_system, 1);
                        break;
                    }
                }
                if (isClosed) {
                    Sdy_ResumeAfterHomeMenu();
                }
            }
        }
        break;
    }
}
#pragma pop
