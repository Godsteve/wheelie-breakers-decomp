/* game/story/menu_ctutorialmenutask__800BF67C.c: CTutorialMenuTask_Main. Belongs to game/story/menu_ctutorialmenutask.c, kept apart because its declarations differ from its neighbours'. */
/* 800BF67C size 0x2E0 proven: RTTI class CTutorialMenuTask, vtable 8026E340; slot 44, state 6 */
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

class TutorialMenuTask : public LwTask {
public:
    u8 saveFirst; /* 0x24 */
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
void TutorialMenuCtrl_Setup(void *self, void *menuData);
void SceneManager_SetOutlineEnabled(void *self, s32 isEnabled);
void *operator_new(u32 size, s32 heap);
LwTask *CSaveLoadTask_ctor(void *self, s32 priority);
s32 TutorialMenuCtrl_Update(void *self);
void SoundManager_Play(void *self, u32 soundId, void *handle, s32 loop, s32 fadeFrames, f32 volume, f32 pitch);
s32 TutorialMenuCtrl_GetCursor(void *self);
void MenuData_Destroy(void);
void FontMgr_ReleaseFont(void *self, s32 font);
void GameData_SetupTutorial(GameData *self, s32 chapter);
LwTask *CRaceGameTask_ctor(void *self, s32 priority);
s32 Pad_IsTrig(void *self, s32 pad, u32 buttons);
LwTask *CMMenuTestTask_ctor(void *self, s32 priority);
void TutorialMenuCtrl_dtor(void *self, s32 flag);
}

/* Main step of the tutorial menu task. Step 0 waits for the files and saves the game first when that was asked
 * for; step 1 runs the menu and starts one of the three tutorials, or goes back to the main menu. */
extern "C" s32 CTutorialMenuTask_Main(TutorialMenuTask *self) {
    void *padManager = g_padManager;

    /* Wait until menu files, texts and both fonts are there. */
    if (self->step == 0) {
        MenuData_Update(self->menuData);
        if (MenuData_IsReady(self->menuData) && TextData_IsReady(gTextData) && FontMgr_IsFontLoaded(gFontMgr, 1)
            && FontMgr_IsFontLoaded(gFontMgr, 2)) {
            TutorialMenuCtrl_Setup(self->ctrl, self->menuData);
            SceneManager_SetOutlineEnabled(g_sceneManager, 1);
            self->step = 1;
            /* Write the save data as a child task and come back. */
            if (self->saveFirst) {
                {
                    void *task = operator_new(0x34, 0);

                    if (task != NULL) {
                        task = CSaveLoadTask_ctor(task, 2);
                    }
                    self->child = (LwTask *)task;
                }
                self->requestState7();
            }
        }
    } else if (self->step == 1) {
        if (TutorialMenuCtrl_Update(self->ctrl) == 0) {
            self->kill();
            SoundManager_Play(gSoundManager, 0x4FC, 0, 0, 0, lbl_803B2FA8, 1.0f);
            /* All three choices free the menu files and fonts and start a race in tutorial mode; only the number of the tutorial differs. */
            switch (TutorialMenuCtrl_GetCursor(self->ctrl)) {
            case 0:
                MenuData_Destroy();
                FontMgr_ReleaseFont(gFontMgr, 1);
                FontMgr_ReleaseFont(gFontMgr, 2);
                GameData_SetupTutorial(gGameData, 0);
                {
                    void *task = operator_new(0x28, 0);

                    if (task != NULL) {
                        task = CRaceGameTask_ctor(task, 2);
                    }
                    self->child = (LwTask *)task;
                }
                break;
            case 1:
                MenuData_Destroy();
                FontMgr_ReleaseFont(gFontMgr, 1);
                FontMgr_ReleaseFont(gFontMgr, 2);
                GameData_SetupTutorial(gGameData, 1);
                {
                    void *task = operator_new(0x28, 0);

                    if (task != NULL) {
                        task = CRaceGameTask_ctor(task, 2);
                    }
                    self->child = (LwTask *)task;
                }
                break;
            case 2:
                MenuData_Destroy();
                FontMgr_ReleaseFont(gFontMgr, 1);
                FontMgr_ReleaseFont(gFontMgr, 2);
                GameData_SetupTutorial(gGameData, 2);
                {
                    void *task = operator_new(0x28, 0);

                    if (task != NULL) {
                        task = CRaceGameTask_ctor(task, 2);
                    }
                    self->child = (LwTask *)task;
                }
                break;
            }
        /* Cancel: back to the main menu. */
        } else if (Pad_IsTrig(padManager, 0, 0x400)) {
            SoundManager_Play(gSoundManager, 0x4F9, 0, 0, 0, lbl_803B2FA8, 1.0f);
            {
                void *task = operator_new(0x24, 0);

                if (task != NULL) {
                    task = CMMenuTestTask_ctor(task, 2);
                }
                self->child = (LwTask *)task;
            }
            if (self->ctrl != NULL) {
                TutorialMenuCtrl_dtor(self->ctrl, 1);
                self->ctrl = NULL;
            }
            self->kill();
        }
    }
    return 0;
}
#pragma cplusplus reset
