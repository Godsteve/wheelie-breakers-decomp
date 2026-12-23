/* game/story/menu_ctuneuptask.c  0x800B6A90-0x800B6C28. File name and borders are suggestions; see docs/regions/story.md. */
#include "wb/story.h"

void *CLwTask_ctor(void *self, s32 priority);
void *CLwTask_dtor(void *self, s16 flag);
s32 CTuneUpTask_Init(void *arg0);
MenuTask *CTuneUpTask_ctor(MenuTask *self, s32 priority);
MenuTask *CTuneUpTask_dtor(MenuTask *self, s32 flag);
extern s32 CTuneUpTask_vtable[];
void FontMgr_LoadFont(void *arg0, s32 arg1);
void MenuData_Create(void);
void MenuData_LoadWithBgm(void *arg0);
s32 TextData_Create(void);
s32 TextData_Load(void *arg0);
s32 TuneUpCtrl_ctor(void *arg0);
void TuneUpCtrl_dtor(void *self, s32 flag);
void __dl__FPv(void *ptr);
extern void *gFontMgr;
extern void *gMenuData;
extern void *gTextData;
s32 operator_new(s32 arg0, s32 arg1);

/* 800B6A90 size 0x4C proven: RTTI class CTuneUpTask, vtable 8026C228; installs the vtable */
/* Constructor of the tune-up menu task. The controller is created later. */
MenuTask *CTuneUpTask_ctor(MenuTask *self, s32 priority) {
    CLwTask_ctor(self, priority);
    self->base.vtable = CTuneUpTask_vtable;
    self->ctrl = NULL;
    self->menuBase = NULL;
    self->base.child = NULL;
    return self;
}

/* 800B6ADC size 0x88 proven: RTTI class CTuneUpTask, vtable 8026C228; vtable slot 08 */
/* Destructor of the tune-up menu task. Frees the controller; the memory of the task is freed only when flag is
 * above 0. */
MenuTask *CTuneUpTask_dtor(MenuTask *self, s32 flag) {
    if (self != NULL) {
        self->base.vtable = CTuneUpTask_vtable;
        if (self->ctrl != NULL) {
            TuneUpCtrl_dtor(self->ctrl, 1);
            self->ctrl = NULL;
        }
        CLwTask_dtor(self, 0);
        if (flag > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}

/* 800B6B64 size 0x94 proven: RTTI class CTuneUpTask, vtable 8026C228; slot 30, state 1 */
s32 CTuneUpTask_Init(void *arg0) {
    s32 var_r3;

    M2C_FIELD(arg0, s32 *, 0x18) = 0;
    var_r3 = operator_new(0x24, 0);
    if (var_r3 != 0) {
        var_r3 = TuneUpCtrl_ctor((void *) var_r3);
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

/* 800B6BF8 size 0x30 proven: RTTI class CTuneUpTask, vtable 8026C228; slot 34, state 2 */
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
extern "C" s32 CTuneUpTask_Start(LwTask *self) {
    self->finishLoading();
    return 0;
}
#pragma cplusplus reset
