/* game/menu/system_pad_err_task__8011D3C8.c: CPadErrTask_WaitLoad. Belongs to game/menu/system_pad_err_task.c, kept apart because its declarations differ from its neighbours'. */
/* 8011D3C8 size 0x94 proven: vtable slot +34 of RTTI class CPadErrTask */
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
extern "C" {
void *operator_new(u32 size, s32 heap);
void CErrorWindow_Create(CErrorWindow *window, void *data);
void CErrorWindow_SetButtonCount(CErrorWindow *window, s32 count);
void *CErrorWindow_ctor(void *self);
void *File_GetData(void *file);
s32 File_IsLoaded(void *file);

class PadErrTask : public LwTask {
public:
    void *file;
    CErrorWindow *window;
    u8 unk1C[4];
    s32 isLost;     /* 0x20 */
};

/* Waits for the file of the error window, builds the window, and starts the task. */
s32 CPadErrTask_WaitLoad(PadErrTask *self) {
    void *window;

    if (File_IsLoaded(self->file)) {
        window = operator_new(0xA0, 0);
        if (window != NULL) {
            window = CErrorWindow_ctor(window);
        }
        self->window = (CErrorWindow *)window;
        CErrorWindow_Create(self->window, File_GetData(self->file));
        CErrorWindow_SetButtonCount(self->window, 0);
        self->isLost = 0;
        /* go on to the Exec step */
        self->start();
    }
    return 0;
}
}
#pragma cplusplus reset
