/* game/menu/save_save_load_task__8011A0D4.c: CSaveLoadTask_ExecPause. Belongs to game/menu/save_save_load_task.c, kept apart because its declarations differ from its neighbours'. */
/* 8011A0D4 size 0x30 proven: vtable slot +48 of RTTI class CSaveLoadTask */
#include "wb/menu.h"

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

/* Saving and loading go on while the game is paused. */
extern "C" s32 CSaveLoadTask_ExecPause(LwTask *self) {
    self->exec();
    return 0;
}
#pragma cplusplus reset
