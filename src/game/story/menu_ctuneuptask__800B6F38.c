/* game/story/menu_ctuneuptask__800B6F38.c: CTuneUpTask_WaitChild. Belongs to game/story/menu_ctuneuptask.c, kept apart because its declarations differ from its neighbours'. */
/* 800B6F38 size 0xF4 proven: RTTI class CTuneUpTask, vtable 8026C228; slot 70, states 7/8 */
#include "wb/story.h"

#pragma cplusplus on
#ifndef LWTASK_CLASS
#define LWTASK_CLASS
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
    LwTask *child; /* 0x14: task that is waited for */
    s32 step;      /* 0x18 */
};
#endif
#ifndef MENUTASK_CLASS
#define MENUTASK_CLASS
class MenuTaskBase : public LwTask {
public:
    void *ctrl;     /* 0x1C */
    void *menuBase; /* 0x20 */
};
#endif
extern "C" {
extern void *gFontMgr;
extern void *gMenuData;
void MenuData_Create(void);
void MenuData_LoadWithBgm(void *self);
void FontMgr_LoadFont(void *self, s32 font);
void *operator_new(u32 size, s32 heap);
void *TuneUpCtrl_ctor(void *self);

/* Runs while a screen that was opened from the tune-up menu is active. When it is dead it is deleted, the menu
 * is built again and goes back to step 0. */
s32 CTuneUpTask_WaitChild(MenuTaskBase *self) {
    void *ctrl;

    if (self->child->isDead()) {
        if (self->child != NULL) {
            delete self->child;
            self->child = NULL;
        }
        /* The other screen may have thrown the menu files away; then they are loaded again. */
        if (gMenuData == NULL) {
            MenuData_Create();
            MenuData_LoadWithBgm(gMenuData);
            self->menuBase = gMenuData;
            FontMgr_LoadFont(gFontMgr, 1);
            FontMgr_LoadFont(gFontMgr, 2);
            self->step = 0;
        } else {
            self->menuBase = gMenuData;
            self->step = 0;
        }
        /* A new controller, because the old one was freed. */
        ctrl = operator_new(0x24, 0);
        if (ctrl != NULL) {
            ctrl = TuneUpCtrl_ctor(ctrl);
        }
        self->ctrl = ctrl;
        self->requestRun();
    }
    return 0;
}
}
#pragma cplusplus reset
