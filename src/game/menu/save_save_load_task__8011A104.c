/* game/menu/save_save_load_task__8011A104.c: CSaveLoadTask_ExecError. Belongs to game/menu/save_save_load_task.c, kept apart because its declarations differ from its neighbours'. */
/* 8011A104 size 0x38 proven: vtable slot +4c of RTTI class CSaveLoadTask */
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
class SaveLoadTask : public LwTask {
public:
    u8 unk14[0x14];
    u8 isError;     /* 0x28 */
};

/* Saving and loading go on during a controller error. That error uses the same window, so isError asks for the
 * save message to be put back afterwards. */
extern "C" s32 CSaveLoadTask_ExecError(SaveLoadTask *self) {
    self->isError = 1;
    self->exec();
    return 0;
}
#pragma cplusplus reset
