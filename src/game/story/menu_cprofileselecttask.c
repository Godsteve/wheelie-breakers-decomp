/* game/story/menu_cprofileselecttask.c  0x800A72F4-0x800A748C. File name and borders are suggestions; see docs/regions/story.md. */
#include "wb/story.h"

void *CLwTask_ctor(void *self, s32 priority);
void *CLwTask_dtor(void *self, s16 flag);
s32 CProfileSelectTask_Init(void *arg0);
MenuTask *CProfileSelectTask_ctor(MenuTask *self, s32 priority);
MenuTask *CProfileSelectTask_dtor(MenuTask *self, s32 flag);
extern s32 CProfileSelectTask_vtable[];
void FontMgr_LoadFont(void *arg0, s32 arg1);
void MenuData_Create(void);
void MenuData_LoadWithBgm(void *arg0);
s32 ProfileSelectCtrl_ctor(void *arg0);
void ProfileSelectCtrl_dtor(void *self, s32 flag);
s32 TextData_Create(void);
s32 TextData_Load(void *arg0);
void __dl__FPv(void *ptr);
extern void *gFontMgr;
extern void *gMenuData;
extern void *gTextData;
s32 operator_new(s32 arg0, s32 arg1);

/* 800A72F4 size 0x4C proven: RTTI class CProfileSelectTask, vtable 8026A238; installs the vtable */
/* Constructor of the profile choice task. */
MenuTask *CProfileSelectTask_ctor(MenuTask *self, s32 priority) {
    CLwTask_ctor(self, priority);
    self->base.vtable = CProfileSelectTask_vtable;
    self->ctrl = NULL;
    self->menuBase = NULL;
    self->base.child = NULL;
    return self;
}

/* 800A7340 size 0x88 proven: RTTI class CProfileSelectTask, vtable 8026A238; vtable slot 08 */
/* Destructor of the profile choice task. Deletes the page; with flag above 0 the object itself too. */
MenuTask *CProfileSelectTask_dtor(MenuTask *self, s32 flag) {
    if (self != NULL) {
        self->base.vtable = CProfileSelectTask_vtable;
        if (self->ctrl != NULL) {
            ProfileSelectCtrl_dtor(self->ctrl, 1);
            self->ctrl = NULL;
        }
        CLwTask_dtor(self, 0);
        if (flag > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}

/* 800A73C8 size 0x94 proven: RTTI class CProfileSelectTask, vtable 8026A238; slot 30, state 1 */
s32 CProfileSelectTask_Init(void *arg0) {
    s32 var_r3;

    M2C_FIELD(arg0, s32 *, 0x18) = 0;
    var_r3 = operator_new(0x20, 0);
    if (var_r3 != 0) {
        var_r3 = ProfileSelectCtrl_ctor((void *) var_r3);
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

/* 800A745C size 0x30 proven: RTTI class CProfileSelectTask, vtable 8026A238; slot 34, state 2 */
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
/* Nothing to load here, so the task starts at once. */
extern "C" s32 CProfileSelectTask_Start(LwTask *self) {
    self->finishLoading();
    return 0;
}
#pragma cplusplus reset
