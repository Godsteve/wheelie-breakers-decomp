/* game/menu/tune_keybord_dwhell_task__80118524.c: CKeybordDwhellTask_ExecChild. Belongs to game/menu/tune_keybord_dwhell_task.c, kept apart because its declarations differ from its neighbours'. */
/* 80118524 size 0xA4 proven: vtable slot +70 of RTTI class CKeybordDwhellTask */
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
void *operator_new(u32 size, s32 heap);
LwTask *CMMenuTestTask_ctor(void *self, s32 priority);
void *CKeybordDwhellMenu_dtor(void *self, s32 mode);

class KeybordDwhellTask : public LwTask {
public:
    LwTask *child;
    s32 step;
    void *menu;
    void *menuCommon;
    u8 fromStory;
};

/* Runs while the game is being saved. When the save task has ended, this task ends too; for a new profile the
 * main menu is started. */
s32 CKeybordDwhellTask_ExecChild(KeybordDwhellTask *self) {
    void *next;

    if (self->child->isEnded()) {
        if (self->fromStory) {
            next = operator_new(0x24, 0);
            if (next != NULL) {
                next = CMMenuTestTask_ctor(next, 2);
            }
            self->child = (LwTask *)next;
        }
        if (self->menu != NULL) {
            CKeybordDwhellMenu_dtor(self->menu, 1);
            self->menu = NULL;
        }
        self->end();
    }
    return 0;
}
}
#pragma cplusplus reset
