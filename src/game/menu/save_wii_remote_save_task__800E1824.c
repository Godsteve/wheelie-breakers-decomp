/* game/menu/save_wii_remote_save_task__800E1824.c: CWiiRemoteSaveTask_dtor. Belongs to game/menu/save_wii_remote_save_task.c, kept apart because its declarations differ from its neighbours'. */
/* 800E1824 size 0x88 proven: vtable slot +08 of RTTI class CWiiRemoteSaveTask */
#include "wb/menu.h"

typedef struct CWiiRemoteSaveTask {
    /* 0x00 */ CLwTask base;
    /* 0x14 */ CLwTask *child;
    /* 0x18 */ void *remoteSave;
} CWiiRemoteSaveTask;

extern void *__vt__CWiiRemoteSaveTask[];
void CWiiRemoteSave_dtor(void *self, s32 flag);
void *CLwTask_dtor(CLwTask *self, s16 flag);
void __dl__FPv(void *ptr);

/* Destructor of the "write to Wii Remote" task: deletes the screen object. flag > 0 also frees the object
 * itself. */
CWiiRemoteSaveTask *CWiiRemoteSaveTask_dtor(CWiiRemoteSaveTask *self, s32 flag) {
    if (self != NULL) {
        self->base.vtable = __vt__CWiiRemoteSaveTask;
        if (self->remoteSave != NULL) {
            CWiiRemoteSave_dtor(self->remoteSave, 1);
            self->remoteSave = NULL;
        }
        CLwTask_dtor(&self->base, 0);
        if (flag > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}
