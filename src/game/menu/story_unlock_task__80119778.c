/* game/menu/story_unlock_task__80119778.c: CUnLockTask_dtor. Belongs to game/menu/story_unlock_task.c, kept apart because its declarations differ from its neighbours'. */
/* 80119778 size 0xB4 proven: vtable slot +08 of RTTI class CUnLockTask */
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
extern void *__vt__CUnLockTask[];
void *CUnLockMenu_dtor(void *self, s32 mode);
void *CLwTask_dtor(void *self, s16 mode);
void __dl__FPv(void *block);

/* Frees the unlock message task and its menu, and a child task that is still there. The task itself is freed
 * only when mode is above 0. */
MenuTaskObj *CUnLockTask_dtor(MenuTaskObj *self, s32 mode) {
    if (self != NULL) {
        ((CLwTask *)self)->vtable = __vt__CUnLockTask;
        if (self->menu != NULL) {
            CUnLockMenu_dtor(self->menu, 1);
            self->menu = NULL;
        }
        if (self->child != NULL) {
            delete self->child;
            self->child = NULL;
        }
        CLwTask_dtor(self, 0);
        if (mode > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}
}
#pragma cplusplus reset
