/* game/menu/title_warning_logo_task__8011F1EC.c: CWarningLogoTask_Exec. Belongs to game/menu/title_warning_logo_task.c, kept apart because its declarations differ from its neighbours'. */
/* 8011F1EC size 0xCC proven: vtable slot +44 of RTTI class CWarningLogoTask */
#include "wb/menu.h"

#pragma cplusplus on
/* CLwTask with its real virtual table; f0C.. are named by slot offset where the role is not known */
class LwTask {
public:
    s32 state;
    s32 priority;
    LwTask *next;
    LwTask *prev;
    virtual ~LwTask();             /* 0x08 */
    virtual void f0C();
    virtual void resume();         /* 0x10 */
    virtual void f14();
    virtual void f18();
    virtual void start();          /* 0x1C: loading is done, run */
    virtual void f20();
    virtual void f24();
    virtual void end();            /* 0x28 */
    virtual s32 isEnded();         /* 0x2C */
    virtual s32 init();            /* 0x30 */
    virtual s32 waitLoad();        /* 0x34 */
    virtual void f38();
    virtual void f3C();
    virtual void f40();
    virtual s32 exec();            /* 0x44 */
};
extern "C" {
extern void *gFontMgr;
extern void *gMenuData;
void *operator_new(u32 size, s32 heap);
void MenuData_Create(void);
void MenuData_LoadWithBgm(void *menuData);
void FontMgr_LoadFont(void *manager, s32 font);
}

/* a task that owns one small menu object */
class MenuTaskObj : public LwTask {
public:
    LwTask *child;
    s32 step;           /* 0 loading, 1 running */
    void *menu;
    void *menuCommon;
};
extern "C" {
extern void *g_padManager;
s32 CWarningLogo_Exec(void *logo);
LwTask *CKonamiLogoTask_ctor(void *self, s32 priority);
void *CWarningLogo_dtor(void *self, s32 mode);
void *CWarningLogoFile_dtor(void *self, s32 mode);
s32 Pad_IsTrigRaw(void *pads, s32 pad, u32 buttons);

/* Shows the warning picture until it is over, then frees it and starts the Konami logo. */
s32 CWarningLogoTask_Exec(MenuTaskObj *self) {
    void *pads = g_padManager;
    void *next;

    if (CWarningLogo_Exec(self->menu) == 0) {
        next = operator_new(0x24, 0);
        if (next != NULL) {
            next = CKonamiLogoTask_ctor(next, 2);
        }
        self->child = (LwTask *)next;
        if (next != NULL) {
            if (self->menu != NULL) {
                CWarningLogo_dtor(self->menu, 1);
                self->menu = NULL;
            }
            if (self->menuCommon != NULL) {
                CWarningLogoFile_dtor(self->menuCommon, 1);
                self->menuCommon = NULL;
            }
            self->end();
        }
    }
    /* the answer is not used */
    Pad_IsTrigRaw(pads, 0, 0x400);
    return 0;
}
}
#pragma cplusplus reset
