/* game/story/menu_cprofiledatatask__800A9574.c: CProfileDataTask_Main. Belongs to game/story/menu_cprofiledatatask.c, kept apart because its declarations differ from its neighbours'. */
/* 800A9574 size 0x2F8 proven: RTTI class CProfileDataTask, vtable 8026A650; slot 44, state 6 */
#include "wb/story.h"

#pragma cplusplus on
extern "C" {
/* scene task base: the vtable pointer sits behind the task's list fields */
class CProfileDataTaskV {
public:
    s32 link[4];
    virtual ~CProfileDataTaskV();
    virtual void vC();
    virtual void v10();
    virtual void Suspend(); /* +14: keep the task while the next one runs */
    virtual void v18();
    virtual void Start(); /* +1C */
    virtual void v20();
    virtual void v24();
    virtual void Finish(); /* +28 */
    void *next; /* 0x14 */
    s32 state; /* 0x18: 0 loading, 1 running */
    u8 isLoad; /* 0x1C */
    u8 fromTitle; /* 0x1D: opened from the title menus, not from the options */
    void *ctrl; /* 0x20 */
    void *menuBase; /* 0x24 */
};
extern void *gFontMgr;
extern void *gTextData;
extern void *g_sceneManager;
typedef struct GameDataMenu {
    u8 unk0[0x3544];
    s32 profileCursor; /* 0x3544 */
} GameDataMenu;
extern GameDataMenu *gGameData;
extern void *gPadErrTask;
void *operator_new(u32 size, s32 heap);
void MenuData_Update(void *self);
s32 MenuData_IsReady(void *self);
s32 TextData_IsReady(void *self);
s32 FontMgr_IsFontLoaded(void *self, s32 font);
void SceneManager_SetOutlineEnabled(void *self, s32 enabled);
void MenuData_StopBgm(void *self);
void GameData_SelectSlot(void *self, s32 slot);
void CPadErrTask_SetWatch(void *self, s32 channel, s32 watch);
void ProfileDataCtrl_Setup(void *self, void *menuBase);
s32 ProfileDataCtrl_Update(void *self);
s32 ProfileDataCtrl_GetResult(void *self);
s32 ProfileDataCtrl_GetSlot(void *self);
void *ProfileDataCtrl_dtor(void *self, s32 flags);
void *CMMenuTestTask_ctor(void *self, s32 priority);
void *CProfileSelectTask_ctor(void *self, s32 priority);
void *CKeybordTask_ctor(void *self, s32 priority, s8 isNewProfile);
void *CSaveLoadTask_ctor(void *self, s32 priority);
void *CTitleTask_ctor(void *self, s32 priority);

/* Main step of the profile list task. State 0 waits for the files, state 1 runs the controller and, when it has
 * finished, creates the task of the next screen according to the result. */
s32 CProfileDataTask_Main(CProfileDataTaskV *self) {
    void *task;

    /* Wait until menu files, texts and both fonts are there. */
    if (self->state == 0) {
        MenuData_Update(self->menuBase);
        if (MenuData_IsReady(self->menuBase) && TextData_IsReady(gTextData) && FontMgr_IsFontLoaded(gFontMgr, 1) && FontMgr_IsFontLoaded(gFontMgr, 2)) {
            ProfileDataCtrl_Setup(self->ctrl, self->menuBase);
            SceneManager_SetOutlineEnabled(g_sceneManager, 1);
            self->state = 1;
        }
    } else if (self->state == 1) {
        /* 0 means that the player has finished with the list. */
        if (ProfileDataCtrl_Update(self->ctrl) == 0) {
            /* Result 0: a used slot was chosen. */
            if (ProfileDataCtrl_GetResult(self->ctrl) == 0) {
                if (self->isLoad) {
                    GameDataMenu *gameData = gGameData;
                    GameData_SelectSlot(gameData, ProfileDataCtrl_GetSlot(self->ctrl));
                }
                /* Opened from the title: go on to the main menu when isLoad is set, else back to the profile choice. */
                if (self->fromTitle) {
                    if (self->isLoad) {
                        task = operator_new(0x24, 0);
                        if (task != NULL) {
                            task = CMMenuTestTask_ctor(task, 2);
                        }
                        self->next = task;
                    } else {
                        task = operator_new(0x24, 0);
                        if (task != NULL) {
                            task = CProfileSelectTask_ctor(task, 2);
                        }
                        self->next = task;
                    }
                    if (self->next != NULL) {
                        self->Finish();
                    }
                } else {
                    self->Finish();
                }
            } else if (ProfileDataCtrl_GetResult(self->ctrl) == 1) {
                GameDataMenu *gameData = gGameData;
                GameData_SelectSlot(gameData, ProfileDataCtrl_GetSlot(self->ctrl));
                task = operator_new(0x28, 0);
                if (task != NULL) {
                    /* Result 1: an empty slot was chosen, so ask for a name on the keyboard screen. */
                    task = CKeybordTask_ctor(task, 2, 1);
                }
                self->next = task;
                self->Finish();
            } else if (ProfileDataCtrl_GetResult(self->ctrl) == 3) {
                task = operator_new(0x34, 0);
                if (task != NULL) {
                    /* Result 3: a slot was deleted, so write the save data and come back here. */
                    task = CSaveLoadTask_ctor(task, 2);
                }
                self->next = task;
                self->Suspend();
            } else if (ProfileDataCtrl_GetResult(self->ctrl) == 2) {
                if (self->fromTitle) {
                    /* Result 2: cancelled. From the title this leads back to the title screen. */
                    gGameData->profileCursor = 0;
                    MenuData_StopBgm(self->menuBase);
                    if (self->ctrl != NULL) {
                        ProfileDataCtrl_dtor(self->ctrl, 1);
                        self->ctrl = NULL;
                    }
                    self->Finish();
                    for (s32 i = 0; i < 4; i++) {
                        /* Stop watching all four controllers for a lost connection. */
                        CPadErrTask_SetWatch(gPadErrTask, i, 0);
                    }
                    task = operator_new(0x30, 0);
                    if (task != NULL) {
                        task = CTitleTask_ctor(task, 2);
                    }
                    self->next = task;
                } else {
                    self->Finish();
                }
            }
        }
    }
    return 0;
}
}
#pragma cplusplus reset
