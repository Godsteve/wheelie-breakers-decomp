/* game/story/menu_coptiontask__800ACDE8.c: COptionTask_Main. Belongs to game/story/menu_coptiontask.c, kept apart because its declarations differ from its neighbours'. */
/* 800ACDE8 size 0x2E4 proven: RTTI class COptionTask, vtable 8026AE88; slot 44, state 6 */
#include "wb/story.h"

#pragma cplusplus on
extern "C" {
/* scene task base: the vtable pointer sits behind the task's list fields */
class COptionTask {
public:
    s32 link[4];
    virtual ~COptionTask();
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
extern void *g_padManager;
void *operator_new(u32 size, s32 heap);
void MenuData_Update(void *self);
s32 MenuData_IsReady(void *self);
s32 TextData_IsReady(void *self);
s32 FontMgr_IsFontLoaded(void *self, s32 font);
void SceneManager_SetOutlineEnabled(void *self, s32 enabled);
s32 Pad_IsTrigRaw(void *self, s32 channel, u32 buttons);
void OptionCtrl_Setup(void *self, void *menuBase);
s32 OptionCtrl_Update(void *self);
s32 OptionCtrl_GetCursor(void *self);
s32 OptionCtrl_GetPage(void *self);
void OptionCtrl_SetCursor(void *self, s32 cursor);
void OptionCtrl_SetPage(void *self, s32 page);
void *CKeybordTask_ctor(void *self, s32 priority, s8 isNewProfile);
void *CKeybordDwhellTask_ctor(void *self, s32 priority, u8 isNewProfile);
void *CPlayerEditTask_ctor(void *self, s32 priority, u8 isNewProfile);
void *CDWhellEditTask_ctor(void *self, s32 priority, u8 isNewProfile);
void *CProfileDataTask_ctor(void *self, s32 priority, s32 isLoad, s32 fromTitle);
void *CUnLockTask_ctor(void *self, s32 priority, s32 unlockId);

/* Main step of the options task. State 0 waits for the files, state 1 runs the controller. A negative cursor
 * from the controller asks for another screen, which then runs as a child of this task. */
s32 COptionTask_Main(COptionTask *self) {
    void *pad = g_padManager;
    void *task;

    /* Wait until menu files, texts and both fonts are there. */
    if (self->state == 0) {
        MenuData_Update(self->menuBase);
        if (MenuData_IsReady(self->menuBase) && TextData_IsReady(gTextData) && FontMgr_IsFontLoaded(gFontMgr, 1) && FontMgr_IsFontLoaded(gFontMgr, 2)) {
            OptionCtrl_Setup(self->ctrl, self->menuBase);
            SceneManager_SetOutlineEnabled(g_sceneManager, 1);
            self->state = 1;
        }
    } else if (self->state == 1) {
        /* The player has left the options. */
        if (OptionCtrl_Update(self->ctrl) == 0) {
            self->Finish();
        } else if (OptionCtrl_GetCursor(self->ctrl) < 0) {
            /* a negative cursor asks for another screen */
            /* Page 2 (edit profile). The cursor is set back to the row that was used. */
            if (OptionCtrl_GetPage(self->ctrl) == 2) {
                switch (OptionCtrl_GetCursor(self->ctrl)) {
                /* Player name. */
                case -1:
                    task = operator_new(0x28, 0);
                    if (task != NULL) {
                        task = CKeybordTask_ctor(task, 2, 0);
                    }
                    self->next = task;
                    OptionCtrl_SetCursor(self->ctrl, 0);
                    break;
                /* Name of the Duel Runner. */
                case -2:
                    task = operator_new(0x28, 0);
                    if (task != NULL) {
                        task = CKeybordDwhellTask_ctor(task, 2, 0);
                    }
                    self->next = task;
                    OptionCtrl_SetCursor(self->ctrl, 1);
                    break;
                /* Look of the character. */
                case -3:
                    task = operator_new(0x28, 0);
                    if (task != NULL) {
                        task = CPlayerEditTask_ctor(task, 2, 0);
                    }
                    self->next = task;
                    OptionCtrl_SetCursor(self->ctrl, 2);
                    break;
                /* Look of the Duel Runner. */
                case -4:
                    task = operator_new(0x28, 0);
                    if (task != NULL) {
                        task = CDWhellEditTask_ctor(task, 2, 0);
                    }
                    self->next = task;
                    OptionCtrl_SetCursor(self->ctrl, 3);
                    break;
                }
            /* Page 6: load a profile. */
            } else if (OptionCtrl_GetPage(self->ctrl) == 6) {
                switch (OptionCtrl_GetCursor(self->ctrl)) {
                case -2:
                    task = operator_new(0x30, 0);
                    if (task != NULL) {
                        task = CProfileDataTask_ctor(task, 2, 1, 0);
                    }
                    self->next = task;
                    OptionCtrl_SetCursor(self->ctrl, 1);
                    break;
                }
            /* Page 5 (DS link): show what was unlocked, then return to the list. */
            } else if (OptionCtrl_GetPage(self->ctrl) == 5) {
                switch (OptionCtrl_GetCursor(self->ctrl)) {
                case -2:
                    task = operator_new(0x28, 0);
                    if (task != NULL) {
                        task = CUnLockTask_ctor(task, 2, 0x10000);
                    }
                    self->next = task;
                    OptionCtrl_SetCursor(self->ctrl, 4);
                    OptionCtrl_SetPage(self->ctrl, 0);
                    break;
                }
            }
            /* Rest until the child task is over. */
            self->Suspend();
        }
        /* The answer is not used. */
        Pad_IsTrigRaw(pad, 0, 0x400);
    }
    return 0;
}
}
#pragma cplusplus reset
