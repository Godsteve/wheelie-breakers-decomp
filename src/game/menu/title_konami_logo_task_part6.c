/* game/menu/title_konami_logo_task_part6.c  0x800E71A4-0x800E7254. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

s32 CKonamiLogoTask_Draw(void *arg0);
void CKonamiLogo_Draw(void *arg0);

/* 800E71A4 size 0x28 proven: vtable slot +68 of RTTI class CKonamiLogoTask */
s32 CKonamiLogoTask_Draw(void *arg0) {
    CKonamiLogo_Draw(M2C_FIELD(arg0, void **, 0x1C));
    return 0;
}

/* 800E71CC size 0x88 proven: vtable slot +70 of RTTI class CKonamiLogoTask */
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

/* Runs while the KONAMI logo task has a child task. When the child has ended, it is deleted and this task asks
 * for its running state again (call f10). */
extern "C" s32 CKonamiLogoTask_ExecChild(ScreenTask *self) {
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
