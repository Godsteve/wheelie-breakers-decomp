/* game/menu/menu_keyboard_task_part5.c  0x800EE508-0x800EE5CC. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

s32 CKeybordTask_Draw(void *arg0);
void CKeybord_Draw(CKeybord *self);

/* 800EE508 size 0x3C proven: vtable slot +68 of RTTI class CKeybordTask */
s32 CKeybordTask_Draw(void *arg0) {
    s32 temp_r0;

    temp_r0 = M2C_FIELD(arg0, s32 *, 0x18);
    if ((temp_r0 != 0) && (temp_r0 == 1)) {
        CKeybord_Draw(M2C_FIELD(arg0, CKeybord **, 0x1C));
    }
    return 0;
}

/* 800EE544 size 0x88 proven: vtable slot +70 of RTTI class CKeybordTask */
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
    TaskBase *child;      /* 0x14 */
};

/* Runs while the player name task has a child task. When the child has ended, it is deleted and this task asks
 * for its running state again (call f10). */
extern "C" s32 CKeybordTask_ExecChild(ScreenTask *self) {
    if (self->child->f2C()) {
        if (self->child != NULL) {
            delete self->child;
            self->child = NULL;
        }
        self->f10();
    }
    return 0;
}
#pragma cplusplus reset
