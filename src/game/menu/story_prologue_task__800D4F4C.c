/* game/menu/story_prologue_task__800D4F4C.c: CPrologueTask_Exec. Belongs to game/menu/story_prologue_task.c, kept apart because its declarations differ from its neighbours'. */
/* 800D4F4C size 0x7C proven: vtable slot +44 of RTTI class CPrologueTask */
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

class CPrologueTask : public LwTask {
public:
    LwTask *child;
    void *prologue;
};

extern "C" {
s32 CPrologue_Exec(void *self);
void *operator_new(u32 size, s32 heap);
LwTask *CStoryScriptTask_ctor(void *memory, s32 priority, s32 scriptId, s32 unused3);

/* Running step of the prologue task. When the prologue is over, it creates the story script task that follows
 * and ends itself. */
s32 CPrologueTask_Exec(CPrologueTask *self) {
    if (CPrologue_Exec(self->prologue) == 0) {
        /* next task: story script 12 */
        LwTask *task = (LwTask *)operator_new(0xCA9C, 0);
        if (task != NULL) {
            task = CStoryScriptTask_ctor(task, 2, 12, 0);
        }
        self->child = task;
        self->end();
    }
    return 0;
}
}

#pragma cplusplus reset
