/* game/story/menu_cprofileselecttask__800A748C.c: CProfileSelectTask_Main. Belongs to game/story/menu_cprofileselecttask.c, kept apart because its declarations differ from its neighbours'. */
/* 800A748C size 0x29C proven: RTTI class CProfileSelectTask, vtable 8026A238; slot 44, state 6 */
#include "wb/story.h"

#pragma cplusplus on
extern "C" {
/* scene task base: the vtable pointer sits behind the task's list fields */
class CProfileSelectTask {
public:
    s32 link[4];
    virtual ~CProfileSelectTask();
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
    void *ctrl; /* 0x1C */
    void *menuBase; /* 0x20 */
};
extern void *gFontMgr;
extern void *gTextData;
extern void *g_sceneManager;
typedef struct GameDataMenu {
    u8 unk0[0x3544];
    s32 profileCursor; /* 0x3544 */
    u8 unk3548[0x7B38 - 0x3548];
    s32 padChannel; /* 0x7B38: controller that runs the menus */
} GameDataMenu;
extern GameDataMenu *gGameData;
extern void *g_padManager;
extern void *gSoundManager;
extern const f32 lbl_803B2FA8; /* default volume */
void *operator_new(u32 size, s32 heap);
void MenuData_Update(void *self);
s32 MenuData_IsReady(void *self);
s32 TextData_IsReady(void *self);
s32 FontMgr_IsFontLoaded(void *self, s32 font);
void SceneManager_SetOutlineEnabled(void *self, s32 enabled);
void MenuData_PlayBgm(void *self, s32 kind);
void MenuData_StopBgm(void *self);
void SoundManager_Play(void *manager, s32 soundId, void **handle, s32 speaker, s32 fadeFrames, f32 volume, f32 pitch);
s32 Pad_IsTrig(void *self, s32 channel, u32 buttons);
void ProfileSelectCtrl_Setup(void *self, void *menuBase);
s32 ProfileSelectCtrl_Update(void *self);
s32 ProfileSelectCtrl_GetCursor(void *self);
void *ProfileSelectCtrl_dtor(void *self, s32 flags);
void *CKeybordTask_ctor(void *self, s32 priority, s8 isNewProfile);
void *CProfileDataTask_ctor(void *self, s32 priority, s32 isLoad, s32 fromTitle);
void *CTitleTask_ctor(void *self, s32 priority);

/* Main step of the profile choice task. State 0 waits for files, texts and fonts; state 1 runs the page and
 * starts the next task. B goes back to the title screen. */
s32 CProfileSelectTask_Main(CProfileSelectTask *self) {
    void *pad = g_padManager;
    void *task;

    if (self->state == 0) {
        MenuData_Update(self->menuBase);
        if (MenuData_IsReady(self->menuBase) && TextData_IsReady(gTextData) && FontMgr_IsFontLoaded(gFontMgr, 1) && FontMgr_IsFontLoaded(gFontMgr, 2)) {
            ProfileSelectCtrl_Setup(self->ctrl, self->menuBase);
            SceneManager_SetOutlineEnabled(g_sceneManager, 1);
            MenuData_PlayBgm(self->menuBase, 0);
            self->state = 1;
        }
    } else if (self->state == 1) {
        s32 channel = gGameData->padChannel;

        if (ProfileSelectCtrl_Update(self->ctrl) == 0) {
            /* Remember the button for the next visit. */
            gGameData->profileCursor = ProfileSelectCtrl_GetCursor(self->ctrl);
            SoundManager_Play(gSoundManager, 0x4FC, NULL, 0, 0, lbl_803B2FA8, 1.0f);
            switch (ProfileSelectCtrl_GetCursor(self->ctrl)) {
            /* New profile: enter a name with the keyboard. */
            case 0:
                task = operator_new(0x28, 0);
                if (task != NULL) {
                    task = CKeybordTask_ctor(task, 2, 1);
                }
                self->next = task;
                break;
            /* The profile list. The third argument tells buttons 1 and 2 apart, probably loading and deleting. */
            case 1:
                task = operator_new(0x30, 0);
                if (task != NULL) {
                    task = CProfileDataTask_ctor(task, 2, 1, 1);
                }
                self->next = task;
                break;
            case 2:
                task = operator_new(0x30, 0);
                if (task != NULL) {
                    task = CProfileDataTask_ctor(task, 2, 0, 1);
                }
                self->next = task;
                break;
            }
            if (self->next != NULL) {
                if (self->ctrl != NULL) {
                    ProfileSelectCtrl_dtor(self->ctrl, 1);
                    self->ctrl = NULL;
                }
                self->Finish();
            }
        /* Button B: stop the music and go back to the title. */
        } else if (Pad_IsTrig(pad, channel, 0x400)) {
            gGameData->profileCursor = 0;
            SoundManager_Play(gSoundManager, 0x4F9, NULL, 0, 0, lbl_803B2FA8, 1.0f);
            MenuData_StopBgm(self->menuBase);
            if (self->ctrl != NULL) {
                ProfileSelectCtrl_dtor(self->ctrl, 1);
                self->ctrl = NULL;
            }
            self->Finish();
            task = operator_new(0x30, 0);
            if (task != NULL) {
                task = CTitleTask_ctor(task, 2);
            }
            self->next = task;
        }
    }
    return 0;
}
}
#pragma cplusplus reset
