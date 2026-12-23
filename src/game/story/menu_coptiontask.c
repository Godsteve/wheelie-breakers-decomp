/* game/story/menu_coptiontask.c  0x800ACC24-0x800ACDE8. File name and borders are suggestions; see docs/regions/story.md. */
#include "wb/story.h"

void *CLwTask_ctor(void *self, s32 priority);
s32 COptionTask_Init(void *arg0);
MenuTask *COptionTask_ctor(MenuTask *self, s32 priority);
extern s32 COptionTask_vtable[];
void FontMgr_LoadFont(void *arg0, s32 arg1);
void MenuData_Create(void);
void MenuData_LoadWithBgm(void *arg0);
OptionCtrl *OptionCtrl_ctor(OptionCtrl *self);
s32 TextData_Create(void);
s32 TextData_Load(void *arg0);
extern void *gFontMgr;
extern void *gMenuData;
extern void *gTextData;
s32 operator_new(s32 arg0, s32 arg1);

/* 800ACC24 size 0x4C proven: RTTI class COptionTask, vtable 8026AE88; installs the vtable */
/* Constructor of the options task. The controller is created later. */
MenuTask *COptionTask_ctor(MenuTask *self, s32 priority) {
    CLwTask_ctor(self, priority);
    self->base.vtable = COptionTask_vtable;
    self->ctrl = NULL;
    self->menuBase = NULL;
    self->base.child = NULL;
    return self;
}

/* 800ACC70 size 0xB4 proven: RTTI class COptionTask, vtable 8026AE88; vtable slot 08 */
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
extern s32 COptionTask_vtable[];
void OptionCtrl_dtor(void *self, s32 flag);
void *CLwTask_dtor(void *self, s16 flag);
void __dl__FPv(void *ptr);

/* Destructor of the options task. Frees the controller and a child task if there is one; the memory of the task
 * is freed only when flag is above 0. */
MenuTaskBase *COptionTask_dtor(MenuTaskBase *self, s32 flag) {
    if (self != NULL) {
        ((CLwTask *)self)->vtable = COptionTask_vtable;
        if (self->ctrl != NULL) {
            OptionCtrl_dtor(self->ctrl, 1);
            self->ctrl = NULL;
        }
        if (self->child != NULL) {
            delete self->child;
            self->child = NULL;
        }
        CLwTask_dtor(self, 0);
        if (flag > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}
}
#pragma cplusplus reset

/* 800ACD24 size 0x94 proven: RTTI class COptionTask, vtable 8026AE88; slot 30, state 1 */
s32 COptionTask_Init(void *arg0) {
    s32 var_r3;

    M2C_FIELD(arg0, s32 *, 0x18) = 0;
    var_r3 = operator_new(0x40, 0);
    if (var_r3 != 0) {
        var_r3 = OptionCtrl_ctor((OptionCtrl *) var_r3);
    }
    M2C_FIELD(arg0, s32 *, 0x1C) = var_r3;
    if ((void *) gMenuData == NULL) {
        MenuData_Create();
        MenuData_LoadWithBgm(gMenuData);
    }
    M2C_FIELD(arg0, void **, 0x20) = (void *) gMenuData;
    TextData_Create();
    TextData_Load(gTextData);
    FontMgr_LoadFont(gFontMgr, 1);
    FontMgr_LoadFont(gFontMgr, 2);
    return 0;
}

/* 800ACDB8 size 0x30 proven: RTTI class COptionTask, vtable 8026AE88; slot 34, state 2 */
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
extern "C" s32 COptionTask_Start(LwTask *self) {
    self->finishLoading();
    return 0;
}
#pragma cplusplus reset
