/* game/menu/tune_dwhell_tune_task__800DCFC8.c: CDwhellTuneTask_Draw. Belongs to game/menu/tune_dwhell_tune_task.c, kept apart because its declarations differ from its neighbours'. */
/* 800DCFC8 size 0x34 proven: vtable slot +68 of RTTI class CDwhellTuneTask */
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

/* Drawing step of the Duel Runner tuning task: draws the menu. */
extern "C" s32 CDwhellTuneTask_Draw(CDwhellTuneTask *self) {
    self->menu->draw();
    return 0;
}

#pragma cplusplus reset
