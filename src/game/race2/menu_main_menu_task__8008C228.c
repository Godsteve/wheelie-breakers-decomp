/* game/race2/menu_main_menu_task__8008C228.c: CMMenuTestTask_OnChildEnd. Belongs to game/race2/menu_main_menu_task.c, kept apart because its declarations differ from its neighbours'. */
/* 8008C228 size 0x160 proven: vtable+70 */
#include "wb/race2.h"

#pragma cplusplus on
extern "C" {
/* scene task base: the vtable pointer sits behind the task's list fields */
class CTask {
public:
    s32 link[4];
    virtual ~CTask();
    virtual void vC();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void Start(); /* +1C */
    virtual void v20();
    virtual void v24();
    virtual void Finish(); /* +28 */
    virtual s32 IsEnd(); /* +2C */
    CTask *next; /* 0x14 */
    s32 nextKind; /* 0x18 0 load menu, 2 back to title */
    void *menu; /* 0x1C */
    MenuData *menuData; /* 0x20 */
};
extern void *gPadErrTask;
extern void *gFontMgr;
extern MenuData *gMenuData;
void *operator_new(u32 size, s32 heap);
void *MainMenu_dtor(void *self, s32 flags);
CTask *CTitleTask_ctor(void *self, s32 taskPriority);
void CPadErrTask_SetWatch(void *self, s32 pad, s32 watch);
void MenuData_Create(void);
void MenuData_LoadWithBgm(MenuData *self);
void FontMgr_LoadFont(void *self, s32 font);
s32 CMMenuTestTask_OnChildEnd(CTask *self);

/* Called while a task runs on top of the main menu. When it has ended, the menu comes back; after saving on the
 * way out (nextKind 2) the title screen follows instead. */
s32 CMMenuTestTask_OnChildEnd(CTask *self) {
    s32 i;

    if (self->next->IsEnd() != 0) {
        if (self->next != NULL) {
            delete self->next;
            self->next = NULL;
        }
        /* On the way to the title: remove the menu and start the title task. */
        if (self->nextKind == 2) {
            CTask *title;
            if (self->menu != NULL) {
                MainMenu_dtor(self->menu, 1);
                self->menu = NULL;
            }
            self->Finish();
            for (i = 0; i < 4; i++) {
                /* The title does not need to watch for lost Wii Remotes. */
                CPadErrTask_SetWatch(gPadErrTask, i, 0);
            }
            title = (CTask *) operator_new(0x30, 0);
            if (title != NULL) {
                title = CTitleTask_ctor(title, 2);
            }
            self->next = title;
        } else {
            /* The other task has removed the shared menu files: load them again. */
            if (gMenuData == NULL) {
                MenuData_Create();
                MenuData_LoadWithBgm(gMenuData);
                self->menuData = gMenuData;
                FontMgr_LoadFont(gFontMgr, 1);
                FontMgr_LoadFont(gFontMgr, 2);
                self->nextKind = 0;
            } else {
                self->menuData = gMenuData;
                self->nextKind = 0;
            }
            self->v10();
        }
    }
    return 0;
}
}
