/* game/story/menu_cstorytitletask.c  0x800BEA5C-0x800BEE14. File name and borders are suggestions; see docs/regions/story.md. */
#include "wb/story.h"

void *CLwTask_ctor(void *self, s32 priority);
void *CLwTask_dtor(void *self, s16 flag);
s32 CStoryTitleTask_Draw(void *arg0);
s32 CStoryTitleTask_Init(MenuTask *self);
MenuTask *CStoryTitleTask_ctor(MenuTask *self, s32 priority);
MenuTask *CStoryTitleTask_dtor(MenuTask *self, s32 flag);
extern s32 CStoryTitleTask_vtable[];
void FontMgr_LoadFont(void *self, s32 font);
void MenuData_Create(void);
void MenuData_LoadWithBgm(void *self);
void MenuData_StopBgm(void *self);
void StoryTitleCtrl_Draw(void *arg0);
void *StoryTitleCtrl_ctor(void *self);
void StoryTitleCtrl_dtor(void *self, s32 flag);
s32 TextData_Create(void);
void TextData_Load(void *self);
void __dl__FPv(void *ptr);
extern void *gFontMgr;
extern void *gMenuData;
extern void *gTextData;
void *operator_new(u32 size, s32 heap);

/* 800BEA5C size 0x4C proven: RTTI class CStoryTitleTask, vtable 8026E118; installs the vtable */
/* Constructor of the stage title task. The controller is created later. */
MenuTask *CStoryTitleTask_ctor(MenuTask *self, s32 priority) {
    CLwTask_ctor(self, priority);
    self->base.vtable = CStoryTitleTask_vtable;
    self->ctrl = NULL;
    self->menuBase = NULL;
    self->base.child = NULL;
    return self;
}

/* 800BEAA8 size 0x88 proven: RTTI class CStoryTitleTask, vtable 8026E118; vtable slot 08 */
/* Destructor of the stage title task. Frees the controller; the memory of the task is freed only when flag is
 * above 0. */
MenuTask *CStoryTitleTask_dtor(MenuTask *self, s32 flag) {
    if (self != NULL) {
        self->base.vtable = CStoryTitleTask_vtable;
        if (self->ctrl != NULL) {
            StoryTitleCtrl_dtor(self->ctrl, 1);
            self->ctrl = NULL;
        }
        CLwTask_dtor(self, 0);
        if (flag > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}

/* 800BEB30 size 0x98 proven: RTTI class CStoryTitleTask, vtable 8026E118; slot 30, state 1 */
/* First step of the stage title task: creates the controller, stops the menu music and requests menu files,
 * texts and fonts. The loading goes on in the background and is awaited in the main step. */
s32 CStoryTitleTask_Init(MenuTask *self) {
    void *ctrl;

    self->base.step = 0;
    ctrl = operator_new(0x28, 0);
    if (ctrl != NULL) {
        ctrl = StoryTitleCtrl_ctor(ctrl);
    }
    self->ctrl = ctrl;
    /* The menu files may still be there from the screen before. */
    if (gMenuData == NULL) {
        MenuData_Create();
        MenuData_LoadWithBgm(gMenuData);
    }
    self->menuBase = gMenuData;
    MenuData_StopBgm(self->menuBase);
    TextData_Create();
    TextData_Load(gTextData);
    /* Fonts 1 and 2 are needed. */
    FontMgr_LoadFont(gFontMgr, 1);
    FontMgr_LoadFont(gFontMgr, 2);
    return 0;
}

/* 800BEBC8 size 0x30 proven: RTTI class CStoryTitleTask, vtable 8026E118; slot 34, state 2 */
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
extern "C" s32 CStoryTitleTask_Start(LwTask *self) {
    self->finishLoading();
    return 0;
}
#pragma cplusplus reset

/* 800BEBF8 size 0x158 proven: RTTI class CStoryTitleTask, vtable 8026E118; slot 44, state 6 */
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
#ifndef STORYTITLETASK_CLASS
#define STORYTITLETASK_CLASS
class StoryTitleTask : public LwTask {
public:
    void *ctrl;     /* 0x1C */
    void *menuBase; /* 0x20 */
};
#endif
extern "C" {
extern void *gFontMgr;
extern void *gGameData;
extern void *gTextData;
extern void *g_sceneManager;
void MenuData_Update(void *self);
s32 MenuData_IsReady(void *self);
void MenuData_StopBgm(void *self);
s32 TextData_IsReady(void *self);
s32 FontMgr_IsFontLoaded(void *self, s32 font);
void StoryTitleCtrl_Setup(void *self, void *menuBase);
s32 StoryTitleCtrl_Update(void *self);
void StoryTitleCtrl_dtor(void *self, s32 flag);
void SceneManager_SetOutlineEnabled(void *self, s32 enabled);
void *GameData_GetActiveSlot(void *self);
void *operator_new(u32 size, s32 heap);
void *CStoryScriptTask_ctor(void *self, s32 priority, s32 stage, s32 mode);

/* Main step of the stage title task. Step 0 waits for the files; step 1 shows the title and then starts part 1
 * of the story script of this stage. */
s32 CStoryTitleTask_Main(StoryTitleTask *self) {
    void *slot;
    void *script;

    /* Wait until menu files, texts and both fonts are there. */
    if (self->step == 0) {
        MenuData_Update(self->menuBase);
        if (MenuData_IsReady(self->menuBase) && TextData_IsReady(gTextData) && FontMgr_IsFontLoaded(gFontMgr, 1) && FontMgr_IsFontLoaded(gFontMgr, 2)) {
            StoryTitleCtrl_Setup(self->ctrl, self->menuBase);
            SceneManager_SetOutlineEnabled(g_sceneManager, 1);
            MenuData_StopBgm(self->menuBase);
            self->step = 1;
        }
    } else if (self->step == 1) {
        if (StoryTitleCtrl_Update(self->ctrl) == 0) {
            self->kill();
            slot = GameData_GetActiveSlot(gGameData);
            script = operator_new(sizeof(CStoryScriptTask), 0);
            if (script != NULL) {
                /* The halfword at +98A of the save slot is the stage. */
                script = CStoryScriptTask_ctor(script, 2, M2C_FIELD(slot, s16 *, 0x98A), 1);
            }
            self->child = (LwTask *)script;
            if (self->child != NULL) {
                if (self->ctrl != NULL) {
                    StoryTitleCtrl_dtor(self->ctrl, 1);
                    self->ctrl = NULL;
                }
                self->kill();
            }
        }
    }
    return 0;
}
}
#pragma cplusplus reset

/* 800BED50 size 0x3C proven: RTTI class CStoryTitleTask, vtable 8026E118; slot 68 */
s32 CStoryTitleTask_Draw(void *arg0) {
    s32 temp_r0;

    temp_r0 = M2C_FIELD(arg0, s32 *, 0x18);
    if ((temp_r0 != 0) && (temp_r0 == 1)) {
        StoryTitleCtrl_Draw(M2C_FIELD(arg0, void **, 0x1C));
    }
    return 0;
}

/* 800BED8C size 0x88 proven: RTTI class CStoryTitleTask, vtable 8026E118; slot 70, states 7/8 */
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
/* Runs while another screen is open on top of the stage title. When that child task is dead it is deleted and
 * the task goes on running. */
extern "C" s32 CStoryTitleTask_WaitChild(LwTask *self) {
    if (self->child->isDead()) {
        if (self->child != NULL) {
            delete self->child;
            self->child = NULL;
        }
        self->requestRun();
    }
    return 0;
}
#pragma cplusplus reset
