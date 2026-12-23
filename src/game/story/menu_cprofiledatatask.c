/* game/story/menu_cprofiledatatask.c  0x800A93A8-0x800A9574. File name and borders are suggestions; see docs/regions/story.md. */
#include "wb/story.h"

void *CLwTask_dtor(void *self, s16 flag);
s32 CProfileDataTask_Init(CProfileDataTask *self);
CProfileDataTask *CProfileDataTask_dtor(CProfileDataTask *self, s32 flag);
extern s32 CProfileDataTask_vtable[];
void FontMgr_LoadFont(void *self, s32 font);
void MenuData_Create(void);
void MenuData_LoadWithBgm(void *self);
void MenuData_PlayBgm(void *self, s32 track);
void *ProfileDataCtrl_ctor(void *self, u8 mode);
void ProfileDataCtrl_dtor(void *self, s32 flag);
s32 TextData_Create(void);
void TextData_Load(void *self);
void __dl__FPv(void *ptr);
extern void *gFontMgr;
extern void *gMenuData;
extern void *gTextData;
void *operator_new(u32 size, s32 heap);

/* 800A93A8 size 0x70 proven: RTTI class CProfileDataTask, vtable 8026A650; installs the vtable */
extern s32 CProfileDataTask_vtable[];
void *CLwTask_ctor(void *self, s32 priority);

typedef struct ProfileDataTask {
    CProfileDataTask task;
    s32 unk28; /* 0x28 */
} ProfileDataTask;

/* Constructor of the task that runs the profile list. With mode 1 the chosen slot is made the active
 * one; with mode 0 it is not (what that mode is for is not known). fromTitle tells that the title screen
 * opened it, which changes the screen that follows. */
ProfileDataTask *CProfileDataTask_ctor(ProfileDataTask *self, s32 priority, s32 mode, s32 fromTitle) {
    CLwTask_ctor(self, priority);
    self->task.base.vtable = CProfileDataTask_vtable;
    self->task.fromTitle = fromTitle;
    self->task.mode = mode;
    self->task.ctrl = NULL;
    self->task.menuBase = NULL;
    self->task.base.child = NULL;
    self->unk28 = 0;
    return self;
}

/* 800A9418 size 0x88 proven: RTTI class CProfileDataTask, vtable 8026A650; vtable slot 08 */
/* Destructor of the profile list task. Frees the controller first; the memory of the task is freed only when
 * flag is above 0. */
CProfileDataTask *CProfileDataTask_dtor(CProfileDataTask *self, s32 flag) {
    if (self != NULL) {
        self->base.vtable = CProfileDataTask_vtable;
        if (self->ctrl != NULL) {
            ProfileDataCtrl_dtor(self->ctrl, 1);
            self->ctrl = NULL;
        }
        CLwTask_dtor(self, 0);
        if (flag > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}

/* 800A94A0 size 0xA4 proven: RTTI class CProfileDataTask, vtable 8026A650; slot 30, state 1 */
/* First step of the task: creates the controller and requests the menu files, texts and fonts. The loading goes
 * on in the background and is awaited in the main step. */
s32 CProfileDataTask_Init(CProfileDataTask *self) {
    void *ctrl;

    self->base.step = 0;
    /* The controller gets the mode: 1 loads the chosen slot, 0 does not. */
    ctrl = operator_new(0x34, 0);
    if (ctrl != NULL) {
        ctrl = ProfileDataCtrl_ctor(ctrl, self->mode);
    }
    self->ctrl = ctrl;
    /* The menu files may still be there from the screen before; then only the music is started. */
    if (gMenuData == NULL) {
        MenuData_Create();
        MenuData_LoadWithBgm(gMenuData);
    } else {
        MenuData_PlayBgm(gMenuData, 0);
    }
    self->menuBase = gMenuData;
    TextData_Create();
    TextData_Load(gTextData);
    /* Fonts 1 and 2 are needed. */
    FontMgr_LoadFont(gFontMgr, 1);
    FontMgr_LoadFont(gFontMgr, 2);
    return 0;
}

/* 800A9544 size 0x30 proven: RTTI class CProfileDataTask, vtable 8026A650; slot 34, state 2 */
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
extern "C" s32 CProfileDataTask_Start(LwTask *self) {
    self->finishLoading();
    return 0;
}
#pragma cplusplus reset
