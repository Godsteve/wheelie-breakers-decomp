/* game/story/menu_cstorytask.c  0x800B942C-0x800B9600. File name and borders are suggestions; see docs/regions/story.md. */
#include "wb/story.h"

void *CLwTask_ctor(void *self, s32 priority);
void *CLwTask_dtor(void *self, s16 flag);
void CStoryCharFile_Load(void *arg0);
s32 CStoryCharFile_ctor(void *arg0);
void CStoryCharFile_dtor(void *self, s32 flag);
s32 CStoryTask_Init(CStoryTask *self);
MenuTask *CStoryTask_ctor(MenuTask *self, s32 priority);
CStoryTask *CStoryTask_dtor(CStoryTask *self, s32 flag);
extern s32 CStoryTask_vtable[];
void FontMgr_LoadFont(void *arg0, s32 arg1);
void MenuData_Create(void);
void MenuData_LoadWithBgm(void *arg0);
s32 StoryCtrl_ctor(void *arg0);
void StoryCtrl_dtor(void *self, s32 flag);
s32 TextData_Create(void);
s32 TextData_Load(void *arg0);
void __dl__FPv(void *ptr);
extern void *gFontMgr;
extern void *gMenuData;
extern void *gTextData;
s32 operator_new(s32 arg0, s32 arg1);

/* 800B942C size 0x4C proven: RTTI class CStoryTask, vtable 8026C8D0; installs the vtable */
/* Constructor of the story menu task. The controller is created later. */
MenuTask *CStoryTask_ctor(MenuTask *self, s32 priority) {
    CLwTask_ctor(self, priority);
    self->base.vtable = CStoryTask_vtable;
    self->ctrl = NULL;
    self->menuBase = NULL;
    self->base.child = NULL;
    return self;
}

/* 800B9478 size 0xA4 proven: RTTI class CStoryTask, vtable 8026C8D0; vtable slot 08 */
/* Destructor of the story menu task. Frees the controller and the character files; the memory of the task is
 * freed only when flag is above 0. */
CStoryTask *CStoryTask_dtor(CStoryTask *self, s32 flag) {
    if (self != NULL) {
        self->base.vtable = CStoryTask_vtable;
        if (self->ctrl != NULL) {
            StoryCtrl_dtor(self->ctrl, 1);
            self->ctrl = NULL;
        }
        if (self->loader != NULL) {
            CStoryCharFile_dtor(self->loader, 1);
            self->loader = NULL;
        }
        CLwTask_dtor(self, 0);
        if (flag > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}

/* 800B951C size 0xB4 proven: RTTI class CStoryTask, vtable 8026C8D0; slot 30, state 1 */
s32 CStoryTask_Init(CStoryTask *self) {
    s32 var_r3;
    s32 var_r3_2;

    self->base.step = 0;
    var_r3 = operator_new(0x20, 0);
    if (var_r3 != 0) {
        var_r3 = StoryCtrl_ctor((void *) var_r3);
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
    var_r3_2 = operator_new(0xC, 0);
    if (var_r3_2 != 0) {
        var_r3_2 = CStoryCharFile_ctor((void *) var_r3_2);
    }
    self->loader = (void *) var_r3_2;
    CStoryCharFile_Load((void *) var_r3_2);
    return 0;
}

/* 800B95D0 size 0x30 proven: RTTI class CStoryTask, vtable 8026C8D0; slot 34, state 2 */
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
extern "C" s32 CStoryTask_Start(LwTask *self) {
    self->finishLoading();
    return 0;
}
#pragma cplusplus reset
