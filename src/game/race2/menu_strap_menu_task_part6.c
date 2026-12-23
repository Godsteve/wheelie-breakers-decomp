/* game/race2/menu_strap_menu_task_part6.c  0x8009785C-0x800978DC. File name and borders are suggestions; see docs/regions/race2.md. */
#include "wb/race2.h"

s32 File_GetData(void *arg0);
s32 File_IsLoaded(void *arg0);
s32 StrapFiles_GetData(StrapFiles *self, s32 arg1);
s32 StrapFiles_IsReady(s32 *arg0);
void StrapFiles_Update(StrapFiles *self);

/* 8009785C size 0x5C likely: polls files | live: ran only where expected */
void StrapFiles_Update(StrapFiles *self) {
    if (((s32) self->state == 1) && (File_IsLoaded(self->file[0]) != 0) && (File_IsLoaded(self->file[1]) != 0)) {
        self->state = 2;
    }
}

/* 800978B8 size 0x14 proven: load state test */
s32 StrapFiles_IsReady(s32 *arg0) {
    return (*arg0 - 2) == 0;
}

/* 800978CC size 0x10 proven: file data getter */
s32 StrapFiles_GetData(StrapFiles *self, s32 arg1) {
    return File_GetData(self->file[arg1]);
}
