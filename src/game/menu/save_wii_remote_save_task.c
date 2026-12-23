/* game/menu/save_wii_remote_save_task.c  0x800E17E0-0x800E1824. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"


/* 800E17E0 size 0x44 proven: writes RTTI vtable of CWiiRemoteSaveTask */
typedef struct CWiiRemoteSaveTask {
    /* 0x00 */ CLwTask base;
    /* 0x14 */ CLwTask *child;
    /* 0x18 */ void *remoteSave;
} CWiiRemoteSaveTask;

extern void *__vt__CWiiRemoteSaveTask[];
void *CLwTask_ctor(CLwTask *self, s32 priority);

/* Constructor of the task that runs the "write to Wii Remote" screen. The screen object itself is made later. */
CWiiRemoteSaveTask *CWiiRemoteSaveTask_ctor(CWiiRemoteSaveTask *self, s32 priority) {
    CLwTask_ctor(&self->base, priority);
    self->base.vtable = __vt__CWiiRemoteSaveTask;
    self->remoteSave = NULL;
    return self;
}
