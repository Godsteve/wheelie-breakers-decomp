/* game/story/menu_ctuneuptask__800B6C28.c: CTuneUpTask_Main. Belongs to game/story/menu_ctuneuptask.c, kept apart because its declarations differ from its neighbours'. */
/* 800B6C28 size 0x2D4 proven: RTTI class CTuneUpTask, vtable 8026C228; slot 44, state 6 */
#include "wb/story.h"

#pragma cplusplus on
class LwTask {
public:
    s32 state;    /* 0x00 */
    s32 priority; /* 0x04 */
    LwTask *next; /* 0x08 */
    LwTask *prev; /* 0x0C */
    virtual ~LwTask();            /* 0x08 */
    virtual s32 getState();       /* 0x0C */
    virtual void requestRun();    /* 0x10 */
    virtual void requestState7(); /* 0x14 */
    virtual void requestState8(); /* 0x18 */
    virtual void finishLoading(); /* 0x1C */
    virtual void sleep();         /* 0x20 */
    virtual void wake();          /* 0x24 */
    virtual void kill();          /* 0x28 */
    virtual s32 isDead();         /* 0x2C */
    LwTask *child;  /* 0x14: task that is waited for */
    s32 step;       /* 0x18: 0 loading, 1 running */
    void *ctrl;     /* 0x1C: input and view of this menu */
    void *menuData; /* 0x20 */
};

extern "C" {
typedef struct GameData {
    /* 0x0000 */ u8 unk0[0x3540];
    /* 0x3540 */ s32 tuneUpCursor;
    /* 0x3544 */ u8 unk3544[8];
    /* 0x354C */ s32 storyCursor;
    /* 0x3550 */ u8 unk3550[0x45E5];
    /* 0x7B35 */ u8 modified;
    /* 0x7B36 */ u8 player;
    /* 0x7B38 */ s32 pad;
} GameData;
extern void *g_padManager;
extern GameData *gGameData;
extern void *gSoundManager;
extern void *gTextData;
extern void *gFontMgr;
extern void *g_sceneManager;
extern const f32 lbl_803B2FA8; /* 1.0f, default volume */
void MenuData_Update(void *self);
s32 MenuData_IsReady(void *self);
s32 TextData_IsReady(void *self);
s32 FontMgr_IsFontLoaded(void *self, s32 font);
void TuneUpCtrl_Setup(void *self, void *menuData);
void SceneManager_SetOutlineEnabled(void *self, s32 isEnabled);
void MenuData_PlayBgm(void *self, s32 track);
s32 TuneUpCtrl_Update(void *self);
s32 TuneUpCtrl_GetCursor(void *self);
void *operator_new(u32 size, s32 heap);
LwTask *CDekkiTuneTask_ctor(void *self, s32 priority);
LwTask *CDwhellTuneTask_ctor(void *self, s32 priority);
LwTask *CCardShopTask_ctor(void *self, s32 priority);
LwTask *CTestRidingTask_ctor(void *self, s32 priority);
LwTask *CWiiRemoteSaveTask_ctor(void *self, s32 priority);
LwTask *CDestinyDrawTask_ctor(void *self, s32 priority);
void TuneUpCtrl_dtor(void *self, s32 flag);
s32 Pad_IsTrig(void *self, s32 pad, u32 buttons);
s32 TuneUpCtrl_IsDeciding(void *self);
void SoundManager_Play(void *self, u32 soundId, void *handle, s32 loop, s32 fadeFrames, f32 volume, f32 pitch);
}

/* Main step of the tune-up menu task. Step 0 waits for the files; step 1 runs the menu, opens the chosen screen
 * as a child task, or ends when the player cancels. */
extern "C" s32 CTuneUpTask_Main(LwTask *self) {
    void *padManager = g_padManager;

    /* Wait until menu files, texts and both fonts are there. */
    if (self->step == 0) {
        MenuData_Update(self->menuData);
        if (MenuData_IsReady(self->menuData) && TextData_IsReady(gTextData) && FontMgr_IsFontLoaded(gFontMgr, 1)
            && FontMgr_IsFontLoaded(gFontMgr, 2)) {
            TuneUpCtrl_Setup(self->ctrl, self->menuData);
            SceneManager_SetOutlineEnabled(g_sceneManager, 1);
            /* The tune-up menus have their own music. */
            MenuData_PlayBgm(self->menuData, 1);
            self->step = 1;
        }
    } else if (self->step == 1) {
        s32 pad = gGameData->pad;

        /* A choice was made. Its number is remembered for the next visit. */
        if (TuneUpCtrl_Update(self->ctrl) == 0) {
            self->kill();
            gGameData->tuneUpCursor = TuneUpCtrl_GetCursor(self->ctrl);
            switch (TuneUpCtrl_GetCursor(self->ctrl)) {
            /* Deck. */
            case 0:
                {
                    void *task = operator_new(0x20, 0);

                    if (task != NULL) {
                        task = CDekkiTuneTask_ctor(task, 2);
                    }
                    self->child = (LwTask *)task;
                }
                break;
            /* Duel Runner. */
            case 1:
                {
                    void *task = operator_new(0x1C, 0);

                    if (task != NULL) {
                        task = CDwhellTuneTask_ctor(task, 2);
                    }
                    self->child = (LwTask *)task;
                }
                break;
            /* Card shop. */
            case 4:
                {
                    void *task = operator_new(0x20, 0);

                    if (task != NULL) {
                        task = CCardShopTask_ctor(task, 2);
                    }
                    self->child = (LwTask *)task;
                }
                break;
            /* Test ride. */
            case 2:
                {
                    void *task = operator_new(0x24, 0);

                    if (task != NULL) {
                        task = CTestRidingTask_ctor(task, 2);
                    }
                    self->child = (LwTask *)task;
                }
                break;
            /* Storing data in the Wii Remote. */
            case 3:
                {
                    void *task = operator_new(0x1C, 0);

                    if (task != NULL) {
                        task = CWiiRemoteSaveTask_ctor(task, 2);
                    }
                    self->child = (LwTask *)task;
                }
                break;
            /* Destiny Draw card. */
            case 5:
                {
                    void *task = operator_new(0x20, 0);

                    if (task != NULL) {
                        task = CDestinyDrawTask_ctor(task, 2);
                    }
                    self->child = (LwTask *)task;
                }
                break;
            }
            /* Free the menu while the other screen runs; it is built again afterwards. */
            if (self->child != NULL) {
                if (self->ctrl != NULL) {
                    TuneUpCtrl_dtor(self->ctrl, 1);
                    self->ctrl = NULL;
                }
                self->requestState7();
            }
        /* Cancel: back to the menu before, with its music. */
        } else if (Pad_IsTrig(padManager, pad, 0x400) && !TuneUpCtrl_IsDeciding(self->ctrl)) {
            gGameData->tuneUpCursor = 0;
            SoundManager_Play(gSoundManager, 0x4F9, 0, 0, 0, lbl_803B2FA8, 1.0f);
            MenuData_PlayBgm(self->menuData, 0);
            self->kill();
        }
    }
    return 0;
}
#pragma cplusplus reset
