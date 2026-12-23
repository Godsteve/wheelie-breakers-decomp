/* game/menu/tune_destiny_draw_task__800DBF7C.c: CDestinyDrawTask_WaitLoad. Belongs to game/menu/tune_destiny_draw_task.c, kept apart because its declarations differ from its neighbours'. */
/* 800DBF7C size 0x50 proven: vtable slot +34 of RTTI class CDestinyDrawTask */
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
    virtual void unk10();
    virtual void startChild();
    virtual void unk18();
    virtual void startExec();
    virtual void unk20();
    virtual void unk24();
    virtual void end();
    virtual s32 isEnded();
};

class CDestinyDrawTask : public LwTask {
public:
    LwTask *child;
    void *destinyDraw;
};

extern "C" {
s32 CDestinyDraw_WaitLoad(void *self);

/* Loading step of the Destiny Draw task: starts the running step when the screen is ready. */
s32 CDestinyDrawTask_WaitLoad(CDestinyDrawTask *self) {
    if (CDestinyDraw_WaitLoad(self->destinyDraw) != 0) {
        self->startExec();
    }
    return 0;
}
}

#pragma cplusplus reset
