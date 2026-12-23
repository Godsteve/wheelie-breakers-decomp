/* game/menu/tune_dwhell_edit_task_part3.c  0x801169B4-0x80116B5C. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

s32 CDWhellEditMenu_ctor(void *arg0);
void *CDWhellEditMenu_dtor(void *self, s32 mode);
s32 CDWhellEditTask_Init(void *arg0);
MenuTask *CDWhellEditTask_dtor(MenuTask *self, s32 mode);
void *CLwTask_dtor(void *arg0, s32 arg1);
void FontMgr_LoadFont(void *arg0, s32 arg1);
void MenuData_Create(void);
void MenuData_LoadWithBgm(void *arg0);
s32 TextData_Create(void);
s32 TextData_Load(void *arg0);
void __dl__FPv(s32 arg0);
extern void *__vt__CDWhellEditTask[];
extern void *gFontMgr;
extern void *gMenuData;
extern void *gTextData;
s32 operator_new(s32 arg0, s32 arg1);

/* 801169B4 size 0x5C proven: writes RTTI vtable of CDWhellEditTask */
extern void *__vt__CDWhellEditTask[];

typedef struct CDWhellEditTask {
    MenuTask task;
    u8 fromStory;
} CDWhellEditTask;

/* Sets up the Duel Runner design task with an empty menu and no child task. fromStory is set when the screen is
 * one step of making a new profile; it decides which screen comes next. */
CDWhellEditTask *CDWhellEditTask_ctor(CDWhellEditTask *self, s32 priority, u8 fromStory) {
    CLwTask_ctor(&self->task.base, priority);
    self->task.base.vtable = __vt__CDWhellEditTask;
    self->fromStory = fromStory;
    self->task.menu = NULL;
    self->task.menuCommon = NULL;
    self->task.child = NULL;
    return self;
}

/* 80116A10 size 0x88 proven: vtable slot +08 of RTTI class CDWhellEditTask */
/* Frees the Duel Runner design task and its menu. The task itself is freed only when mode is above 0. */
MenuTask *CDWhellEditTask_dtor(MenuTask *self, s32 mode) {
    if (self != NULL) {
        self->base.vtable = __vt__CDWhellEditTask;
        if (self->menu != NULL) {
            CDWhellEditMenu_dtor(self->menu, 1);
            self->menu = NULL;
        }
        CLwTask_dtor(&self->base, 0);
        if (mode > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}

/* 80116A98 size 0x94 proven: vtable slot +30 of RTTI class CDWhellEditTask */
s32 CDWhellEditTask_Init(void *arg0) {
    s32 var_r3;

    M2C_FIELD(arg0, s32 *, 0x18) = 0;
    var_r3 = operator_new(0x28, 0);
    if (var_r3 != 0) {
        var_r3 = CDWhellEditMenu_ctor((void *) var_r3);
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

/* 80116B2C size 0x30 proven: vtable slot +34 of RTTI class CDWhellEditTask */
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

/* Loading step of the Duel Runner design task. There is nothing to wait for here, so the task goes on to its
 * Exec step at once. */
extern "C" s32 CDWhellEditTask_WaitLoad(LwTask *self) {
    self->start();
    return 0;
}
#pragma cplusplus reset
