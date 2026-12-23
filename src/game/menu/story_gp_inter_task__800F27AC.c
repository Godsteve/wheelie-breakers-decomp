/* game/menu/story_gp_inter_task__800F27AC.c: CGPInterTask_ExecChild. Belongs to game/menu/story_gp_inter_task.c, kept apart because its declarations differ from its neighbours'. */
/* 800F27AC size 0x100 proven: vtable slot +70 of RTTI class CGPInterTask */
#include "wb/menu.h"

#pragma cplusplus on
class TaskBase {
public:
    s32 state_;         /* 0x0 */
    s32 priority;       /* 0x4 */
    TaskBase *next;       /* 0x8 */
    TaskBase *prev;       /* 0xC */
    virtual ~TaskBase();  /* vtable at 0x10 */
    virtual void f0C();
    virtual void f10();
    virtual void f14();
    virtual void f18();
    virtual void f1C();
    virtual void f20();
    virtual void f24();
    virtual void f28();
    virtual s32 f2C();  /* true when the task is finished */
};

class ScreenTask : public TaskBase {
public:
    TaskBase *child;    /* 0x14 */
    s32 state;          /* 0x18: 0 loading, 1 running */
    void *menu;         /* 0x1C */
    void *menuData;     /* 0x20 */
};

extern "C" {
void *operator_new(u32 size, s32 heap);
extern void *gFontMgr;
extern void *gMenuData;
void MenuData_Create(void);
void MenuData_LoadWithBgm(void *self);
void FontMgr_LoadFont(void *self, s32 font);
void *CGPInterMenu_ctor(void *self);
}

/* Runs while the Intermission task waits for a child task (tune-up or saving). When the child has ended it is
 * deleted, the menu data and the menu are made again if they are gone, and this task goes on. Always returns 0. */
extern "C" s32 CGPInterTask_ExecChild(ScreenTask *self) {
    /* slot 2C: has the child ended? */
    if (self->child->f2C()) {
        if (self->child != NULL) {
            delete self->child;
            self->child = NULL;
        }
        /* the child freed the menu data: load it and the fonts again */
        if (gMenuData == NULL) {
            MenuData_Create();
            MenuData_LoadWithBgm(gMenuData);
            self->menuData = gMenuData;
            FontMgr_LoadFont(gFontMgr, 1);
            FontMgr_LoadFont(gFontMgr, 2);
            self->state = 0;
        } else {
            self->menuData = gMenuData;
            self->state = 0;
        }
        /* the menu was deleted before the child started */
        if (self->menu == NULL) {
            void *menu = operator_new(0x24, 0);

            if (menu != NULL) {
                menu = CGPInterMenu_ctor(menu);
            }
            self->menu = menu;
        }
        /* slot 10: run this task again, from state 0 */
        self->f10();
    }
    return 0;
}
#pragma cplusplus reset
