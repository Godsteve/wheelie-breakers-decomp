/* game/menu/title_opening_task__800EDCB0.c: COpeningTask_Exec. Belongs to game/menu/title_opening_task.c, kept apart because its declarations differ from its neighbours'. */
/* 800EDCB0 size 0x9C proven: vtable slot +44 of RTTI class COpeningTask */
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
    void *opening;      /* 0x14 */
    u8 noTitle;         /* 0x18: do not go on to the title screen */
};

extern "C" {
void *operator_new(u32 size, s32 heap);
void COpening_Exec(void *self);
s32 COpening_IsFinished(void *self);
void *COpening_dtor(void *self, s16 destroy);
void *CTitleTask_ctor(void *self, s32 priority);
}

/* Running step of the opening task. When the demo is over, it is deleted, the title screen task is created
 * unless noTitle is set, and this task ends (call f28). */
extern "C" s32 COpeningTask_Exec(ScreenTask *self) {
    COpening_Exec(self->opening);
    if (COpening_IsFinished(self->opening)) {
        if (self->opening != NULL) {
            COpening_dtor(self->opening, 1);
            self->opening = NULL;
        }
        if (self->noTitle == 0) {
            void *task = operator_new(0x30, 0);

            if (task != NULL) {
                CTitleTask_ctor(task, 2);
            }
        }
        self->f28();
    }
    return 0;
}
#pragma cplusplus reset
