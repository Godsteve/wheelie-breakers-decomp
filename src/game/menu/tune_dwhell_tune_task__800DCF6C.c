/* game/menu/tune_dwhell_tune_task__800DCF6C.c: CDwhellTuneTask_Exec. Belongs to game/menu/tune_dwhell_tune_task.c, kept apart because its declarations differ from its neighbours'. */
/* 800DCF6C size 0x5C proven: vtable slot +44 of RTTI class CDwhellTuneTask */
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

class CDwhellTuneTask : public LwTask {
public:
    LwTask *unk14;
    TuneProc *menu;
    LwTask *child;
};

/* Running step of the Duel Runner tuning task: runs the menu and ends the task when the menu is closed. */
extern "C" s32 CDwhellTuneTask_Exec(CDwhellTuneTask *self) {
    if (self->menu->exec() == 0) {
        self->end();
    }
    return 0;
}

#pragma cplusplus reset
