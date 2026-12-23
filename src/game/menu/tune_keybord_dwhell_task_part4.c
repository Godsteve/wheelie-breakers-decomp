/* game/menu/tune_keybord_dwhell_task_part4.c  0x80118310-0x80118340. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"


/* 80118310 size 0x30 proven: vtable slot +34 of RTTI class CKeybordDwhellTask */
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

/* Loading step of the Duel Runner name task. There is nothing to wait for here, so the task goes on to its Exec
 * step at once. */
extern "C" s32 CKeybordDwhellTask_WaitLoad(LwTask *self) {
    self->start();
    return 0;
}
#pragma cplusplus reset
