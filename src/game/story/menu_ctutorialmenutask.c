/* game/story/menu_ctutorialmenutask.c  0x800BF4D8-0x800BF67C. File name and borders are suggestions; see docs/regions/story.md. */
#include "wb/story.h"

void *CLwTask_ctor(void *self, s32 priority);
void *CLwTask_dtor(void *self, s16 flag);
s32 CTutorialMenuTask_Init(CTutorialMenuTask *self);
void CTutorialMenuTask_SetSaveFlag(CTutorialMenuTask *self, s8 arg1);
CTutorialMenuTask *CTutorialMenuTask_ctor(CTutorialMenuTask *self, s32 priority);
MenuTask *CTutorialMenuTask_dtor(MenuTask *self, s32 flag);
extern s32 CTutorialMenuTask_vtable[];
void FontMgr_LoadFont(void *arg0, s32 arg1);
void MenuData_Create(void);
void MenuData_LoadWithBgm(void *arg0);
s32 TextData_Create(void);
s32 TextData_Load(void *arg0);
s32 TutorialMenuCtrl_ctor(void *arg0);
void TutorialMenuCtrl_dtor(void *self, s32 flag);
void __dl__FPv(void *ptr);
extern void *gFontMgr;
extern void *gMenuData;
extern void *gTextData;
s32 operator_new(s32 arg0, s32 arg1);

/* 800BF4D8 size 0x50 proven: RTTI class CTutorialMenuTask, vtable 8026E340; installs the vtable */
/* Constructor of the tutorial menu task. The controller is created later; saving at the start is off. */
CTutorialMenuTask *CTutorialMenuTask_ctor(CTutorialMenuTask *self, s32 priority) {
    CLwTask_ctor(self, priority);
    self->base.vtable = CTutorialMenuTask_vtable;
    self->ctrl = NULL;
    self->menuBase = NULL;
    self->base.child = NULL;
    self->saveFlag = 0;
    return self;
}

/* 800BF528 size 0x88 proven: RTTI class CTutorialMenuTask, vtable 8026E340; vtable slot 08 */
/* Destructor of the tutorial menu task. Frees the controller; the memory of the task is freed only when flag is
 * above 0. */
MenuTask *CTutorialMenuTask_dtor(MenuTask *self, s32 flag) {
    if (self != NULL) {
        self->base.vtable = CTutorialMenuTask_vtable;
        if (self->ctrl != NULL) {
            TutorialMenuCtrl_dtor(self->ctrl, 1);
            self->ctrl = NULL;
        }
        CLwTask_dtor(self, 0);
        if (flag > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}

/* 800BF5B0 size 0x8 tested: stores byte +24, tested before the save task starts | live: called with 1 a CSaveLoadTask is made, with 0 not */
void CTutorialMenuTask_SetSaveFlag(CTutorialMenuTask *self, s8 arg1) {
    self->saveFlag = (u8) arg1;
}

/* 800BF5B8 size 0x94 proven: RTTI class CTutorialMenuTask, vtable 8026E340; slot 30, state 1 */
s32 CTutorialMenuTask_Init(CTutorialMenuTask *self) {
    s32 var_r3;

    self->base.step = 0;
    var_r3 = operator_new(0x24, 0);
    if (var_r3 != 0) {
        var_r3 = TutorialMenuCtrl_ctor((void *) var_r3);
    }
    self->ctrl = (void *) var_r3;
    if ((void *) gMenuData == NULL) {
        MenuData_Create();
        MenuData_LoadWithBgm(gMenuData);
    }
    self->menuBase = gMenuData;
    TextData_Create();
    TextData_Load(gTextData);
    FontMgr_LoadFont(gFontMgr, 1);
    FontMgr_LoadFont(gFontMgr, 2);
    return 0;
}

/* 800BF64C size 0x30 proven: RTTI class CTutorialMenuTask, vtable 8026E340; slot 34, state 2 */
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
/* Start step: tells the task system that loading is over. Always returns 0. */
extern "C" s32 CTutorialMenuTask_Start(LwTask *self) {
    self->finishLoading();
    return 0;
}
#pragma cplusplus reset
