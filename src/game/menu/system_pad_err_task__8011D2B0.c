/* game/menu/system_pad_err_task__8011D2B0.c: CPadErrTask_Create. Belongs to game/menu/system_pad_err_task.c, kept apart because its declarations differ from its neighbours'. */
/* 8011D2B0 size 0xB4 proven: creates singleton lbl_803B2068 */
#include "wb/menu.h"

extern void *__vt__CPadErrTask[];
extern void *gPadErrTask;
void *operator_new(u32 size, s32 heap);

typedef struct PadErrTask {
    CLwTask base;
    void *file;
    CErrorWindow *window;
    u8 unk1C;
    u8 isOpen;          /* 0x1D */
    u8 unk1E[2];
    s32 isLost;
    u8 unk24;
    u8 watch[4];        /* 0x25 */
    u8 needConnect[4];  /* 0x29 */
    u8 unk2D[4];
    u8 unk31[4];
} PadErrTask;

/* Makes the one task that watches the controllers, if it does not exist yet. No pad is watched at first. The
 * parameter is not used. */
void CPadErrTask_Create(void *self) {
    s32 pad;

    if (gPadErrTask == NULL) {
        PadErrTask *task = operator_new(sizeof(PadErrTask), 0);
        if (task != NULL) {
            CLwTask_ctor(&task->base, 3);
            task->base.vtable = __vt__CPadErrTask;
            task->file = NULL;
            task->unk24 = 0;
            for (pad = 0; pad < 4; pad++) {
                task->watch[pad] = 0;
                task->needConnect[pad] = 1;
                task->unk2D[pad] = 1;
                task->unk31[pad] = 1;
            }
            task->isOpen = 0;
        }
        gPadErrTask = task;
    }
}
