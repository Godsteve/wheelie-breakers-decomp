/* game/menu/story_unlock_task__801198F4.c: CUnLockTask_Exec. Belongs to game/menu/story_unlock_task.c, kept apart because its declarations differ from its neighbours'. */
/* 801198F4 size 0xD8 proven: vtable slot +44 of RTTI class CUnLockTask */
#include "wb/menu.h"

extern void *g_sceneManager;
extern void *gTextData;
extern void *gFontMgr;
void MenuData_Update(void *self);
s32 MenuData_IsReady(void *self);
s32 TextData_IsReady(void *self);
s32 FontMgr_IsFontLoaded(void *self, s32 kind);
void CUnLockMenu_Start(void *self, void *menuData);
s32 CUnLockMenu_Exec(void *self);
void SceneManager_SetOutlineEnabled(void *self, s32 enabled);

#pragma cplusplus on
extern "C" {
class CUnLockTask {
public:
    u8 task[0x10];
    virtual void f08();
    virtual void f0C();
    virtual void f10();
    virtual void f14();
    virtual void f18();
    virtual void f1C();
    virtual void f20();
    virtual void f24();
    virtual void f28();
    u8 unk14[4];
    s32 state;      /* 0x18: 0 loading, 1 running */
    void *menu;     /* 0x1C */
    void *menuData; /* 0x20 */
};

/* Main step of the unlock message task: waits for the files, then runs the menu until the last message is
 * closed. */
s32 CUnLockTask_Exec(CUnLockTask *self) {
    s32 state = self->state;

    if (state == 0) {
        MenuData_Update(self->menuData);
        /* wait until the menu files, the texts and both fonts are loaded, then open the menu */
        if (MenuData_IsReady(self->menuData) && TextData_IsReady(gTextData) &&
            FontMgr_IsFontLoaded(gFontMgr, 1) && FontMgr_IsFontLoaded(gFontMgr, 2)) {
            CUnLockMenu_Start(self->menu, self->menuData);
            SceneManager_SetOutlineEnabled(g_sceneManager, 1);
            self->state = 1;
        }
    } else if (state == 1) {
        if (CUnLockMenu_Exec(self->menu) == 0) {
            /* all messages were read: end the task */
            self->f28();
        }
    }
    return 0;
}
}
#pragma cplusplus reset
