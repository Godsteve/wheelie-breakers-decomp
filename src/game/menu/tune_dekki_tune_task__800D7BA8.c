/* game/menu/tune_dekki_tune_task__800D7BA8.c: CDekkiTuneTask_ExecChild. Belongs to game/menu/tune_dekki_tune_task.c, kept apart because its declarations differ from its neighbours'. */
/* 800D7BA8 size 0xA4 proven: vtable slot +70 of RTTI class CDekkiTuneTask */
#include "wb/menu.h"

#pragma cplusplus on

class LwTask {
public:
    s32 state;
    s32 priority;
    LwTask *next;
    LwTask *prev;
    virtual ~LwTask();
    virtual void unk0C();
    virtual void resume();
    virtual void startChild();
    virtual void unk18();
    virtual void startExec();
    virtual void unk20();
    virtual void unk24();
    virtual void end();
    virtual s32 isEnded();
};

#pragma cplusplus on

class TuneProc {
public:
    virtual s32 waitLoad();
    virtual s32 exec();
    virtual void draw();
    virtual void release();
};

class CDekkiTuneTask : public LwTask {
public:
    LwTask *unk14;
    TuneProc *menu;
    LwTask *child;
};

/* Runs while the task has a child task. When the child has ended, it is deleted, the task goes on and the menu
 * is drawn again. */
extern "C" s32 CDekkiTuneTask_ExecChild(CDekkiTuneTask *self) {
    if (self->child->isEnded()) {
        if (self->child != NULL) {
            delete self->child;
            self->child = NULL;
        }
        self->resume();
        if (self->menu != NULL) {
            self->menu->draw();
        }
    }
    return 0;
}

#pragma cplusplus reset
