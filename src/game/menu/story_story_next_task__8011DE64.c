/* game/menu/story_story_next_task__8011DE64.c: CStoryNextTask_ExecChild. Belongs to game/menu/story_story_next_task.c, kept apart because its declarations differ from its neighbours'. */
/* 8011DE64 size 0xF4 proven: vtable slot +70 of RTTI class CStoryNextTask */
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
void *CStoryNextMenu_ctor(void *self);
}

/* Runs while the "next stage" task waits for its child task. When the child has ended, it is freed, the menu
 * files are loaded again if they are gone, and the task goes on. */
extern "C" s32 CStoryNextTask_ExecChild(MenuTaskObj *self) {
    void *menu;

    if (self->child->isEnded()) {
        if (self->child != NULL) {
            delete self->child;
            self->child = NULL;
        }
        /* the child freed the shared menu data: load it again */
        if (gMenuData == NULL) {
            MenuData_Create();
            MenuData_LoadWithBgm(gMenuData);
            self->menuCommon = gMenuData;
            FontMgr_LoadFont(gFontMgr, 1);
            FontMgr_LoadFont(gFontMgr, 2);
            self->step = 0;
        } else {
            self->menuCommon = gMenuData;
            self->step = 0;
        }
        /* make a new menu */
        menu = operator_new(0x24, 0);
        if (menu != NULL) {
            menu = CStoryNextMenu_ctor(menu);
        }
        self->menu = menu;
        /* back to the Exec step */
        self->resume();
    }
    return 0;
}
#pragma cplusplus reset
