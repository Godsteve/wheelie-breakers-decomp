/* game/menu/save_load_task__80119E68.c: CLoadTask_ExecChild. Belongs to game/menu/save_load_task.c, kept apart because its declarations differ from its neighbours'. */
/* 80119E68 size 0xAC proven: vtable slot +70 of RTTI class CLoadTask */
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
void *CProfileDataTask_ctor(void *self, s32 priority, s32 a, s32 b);

class LoadTask : public LwTask {
public:
    LwTask *child;
};

/* Runs while the save file is loaded. When that is done, the profile screen is started and this task ends. */
s32 CLoadTask_ExecChild(LoadTask *self) {
    void *next;

    if (self->child->isEnded()) {
        if (self->child != NULL) {
            delete self->child;
            self->child = NULL;
        }
        next = operator_new(0x30, 0);
        if (next != NULL) {
            CProfileDataTask_ctor(next, 2, 1, 1);
        }
        self->end();
    }
    return 0;
}
}
#pragma cplusplus reset
