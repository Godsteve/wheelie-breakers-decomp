/* game/race2/menu_title_task__8008A210.c: TitleFiles_Load. Belongs to game/race2/menu_title_task.c, kept apart because its declarations differ from its neighbours'. */
/* 8008A210 size 0xC8 proven: opens title files */
#include "wb/race2.h"

#pragma pool_strings on
void *operator_new(u32 size, s32 heap);
void *File_ctorPriority(void *self, const char *path, u8 heap, s8 priority);

/* Starts loading the three files of the title screen. Does nothing if that has already been done. */
void TitleFiles_Load(TitleFiles *self) {
    if (self->bgFile == NULL) {
        void *file = operator_new(0x10C, 1);
        if (file != NULL) {
            file = File_ctorPriority(file, "Menu/titlebg.brres", 1, 1);
        }
        self->bgFile = file;
        file = operator_new(0x10C, 1);
        if (file != NULL) {
            file = File_ctorPriority(file, "Menu/titlebg_pos.brres", 1, 1);
        }
        self->posFile = file;
        file = operator_new(0x10C, 1);
        if (file != NULL) {
            file = File_ctorPriority(file, "Menu/titleicon.brres", 1, 1);
        }
        self->iconFile = file;
        self->state = 1;
    }
}
