/* game/menu/tune_player_edit_task__80115594.c: CPlayerEditTask_ExecChild. Belongs to game/menu/tune_player_edit_task.c, kept apart because its declarations differ from its neighbours'. */
/* 80115594 size 0x88 proven: vtable slot +70 of RTTI class CPlayerEditTask */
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
class ParentTask : public LwTask {
public:
    LwTask *child;
};

/* Runs while the task waits for a child task: when the child has ended, deletes it and lets this task run
 * again. Always returns 0. */
extern "C" s32 CPlayerEditTask_ExecChild(ParentTask *self) {
    if (self->child->isEnded()) {
        if (self->child != NULL) {
            delete self->child;
            self->child = NULL;
        }
        self->resume();
    }
    return 0;
}
#pragma cplusplus reset
