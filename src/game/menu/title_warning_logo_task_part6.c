/* game/menu/title_warning_logo_task_part6.c  0x8011F2B8-0x8011F368. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

s32 CWarningLogoTask_Draw(void *arg0);
void CWarningLogo_Draw(void *arg0);

/* 8011F2B8 size 0x28 proven: vtable slot +68 of RTTI class CWarningLogoTask */
s32 CWarningLogoTask_Draw(void *arg0) {
    CWarningLogo_Draw(M2C_FIELD(arg0, void **, 0x1C));
    return 0;
}

/* 8011F2E0 size 0x88 proven: vtable slot +70 of RTTI class CWarningLogoTask */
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
class ParentTask : public LwTask {
public:
    LwTask *child;
};

/* Runs while the task waits for its child task. When the child has ended, it is freed and the task goes on. */
extern "C" s32 CWarningLogoTask_ExecChild(ParentTask *self) {
    if (self->child->isEnded()) {
        if (self->child != NULL) {
            delete self->child;
            self->child = NULL;
        }
        self->resume();
    }
    return 0;
}
#pragma cplusplus reset
