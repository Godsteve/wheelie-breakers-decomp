/* game/menu/menu_keyboard_task__800EE3A4.c: CKeybordTask_Exec. Belongs to game/menu/menu_keyboard_task.c, kept apart because its declarations differ from its neighbours'. */
/* 800EE3A4 size 0x164 proven: vtable slot +44 of RTTI class CKeybordTask */
#include "wb/menu.h"

#pragma cplusplus on
class TaskBase {
public:
    s32 state_;         /* 0x0 */
    s32 priority;       /* 0x4 */
    TaskBase *next;       /* 0x8 */
    TaskBase *prev;       /* 0xC */
    virtual ~TaskBase();  /* vtable at 0x10 */
    virtual void f0C();
    virtual void f10();
    virtual void f14();
    virtual void f18();
    virtual void f1C();
    virtual void f20();
    virtual void f24();
    virtual void f28();
    virtual s32 f2C();  /* true when the task is finished */
};

class ScreenTask : public TaskBase {
public:
    TaskBase *child;      /* 0x14 */
    s32 state;          /* 0x18: 0 loading, 1 running */
    void *keyboard;     /* 0x1C */
    void *menuData;     /* 0x20 */
    u8 isNewProfile;    /* 0x24 */
};

extern "C" {
void *operator_new(u32 size, s32 heap);
extern void *gTextData;
extern void *gFontMgr;
extern void *g_sceneManager;
s32 TextData_IsReady(void *self);
s32 FontMgr_IsFontLoaded(void *self, s32 font);
void MenuData_Update(void *self);
s32 MenuData_IsReady(void *self);
void SceneManager_SetOutlineEnabled(void *self, s32 enabled);
void CKeybord_Start(void *self, void *menuData);
s32 CKeybord_Exec(void *self);
s32 CKeybord_GetResult(void *self);
void *CPlayerEditTask_ctor(void *self, s32 priority, u8 isNewProfile);
void *CProfileDataTask_ctor(void *self, s32 priority, s32 mode, s32 option);
}

/* Running step of the player name task. state 0 waits for menu data, texts and fonts, state 1 runs the
 * keyboard. For a new profile the next task follows: the player edit screen after a name was given, or the
 * profile screen after leaving with B. */
extern "C" s32 CKeybordTask_Exec(ScreenTask *self) {
    if (self->state == 0) {
        MenuData_Update(self->menuData);
        /* everything is loaded: start the keyboard */
        if (MenuData_IsReady(self->menuData) && TextData_IsReady(gTextData) && FontMgr_IsFontLoaded(gFontMgr, 1) && FontMgr_IsFontLoaded(gFontMgr, 2)) {
            CKeybord_Start(self->keyboard, self->menuData);
            SceneManager_SetOutlineEnabled(g_sceneManager, 1);
            self->state = 1;
        }
    } else if (self->state == 1) {
        /* the keyboard is finished */
        if (!CKeybord_Exec(self->keyboard)) {
            /* not -1: a name was given */
            if (CKeybord_GetResult(self->keyboard) != -1) {
                if (self->isNewProfile) {
                    void *task = operator_new(0x28, 0);

                    if (task != NULL) {
                        task = CPlayerEditTask_ctor(task, 2, self->isNewProfile);
                    }
                    self->child = (TaskBase *) task;
                }
                self->f28();
            } else {
                if (self->isNewProfile) {
                    void *task = operator_new(0x30, 0);

                    if (task != NULL) {
                        /* -1: the player left, go back to the profile screen */
                        task = CProfileDataTask_ctor(task, 2, 1, 1);
                    }
                    self->child = (TaskBase *) task;
                }
                self->f28();
            }
        }
    }
    return 0;
}
#pragma cplusplus reset
