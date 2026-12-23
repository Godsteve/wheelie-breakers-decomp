/* game/menu/tune_destiny_draw_task__800DC044.c: CDestinyDrawTask_ExecChild. Belongs to game/menu/tune_destiny_draw_task.c, kept apart because its declarations differ from its neighbours'. */
/* 800DC044 size 0x98 proven: vtable slot +70 of RTTI class CDestinyDrawTask */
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

class CDestinyDrawTask : public LwTask {
public:
    LwTask *unk14;
    void *destinyDraw;
    LwTask *child;
};

extern "C" {
void CDestinyDraw_Draw(void *self);

/* Runs while the task has a child task. When the child has ended, it is deleted, the task goes on and the
 * screen is drawn again. */
s32 CDestinyDrawTask_ExecChild(CDestinyDrawTask *self) {
    if (self->child->isEnded()) {
        if (self->child != NULL) {
            delete self->child;
            self->child = NULL;
        }
        self->resume();
        if (self->destinyDraw != NULL) {
            CDestinyDraw_Draw(self->destinyDraw);
        }
    }
    return 0;
}
}

#pragma cplusplus reset
