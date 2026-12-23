/* game/race2/menu_title_task__8008A3C4.c: CTitleTask_dtor. Belongs to game/race2/menu_title_task.c, kept apart because its declarations differ from its neighbours'. */
/* 8008A3C4 size 0xA4 proven: CTitleTask vtable+08 */
#include "wb/race2.h"

extern void *CTitleTask_vtable[];
typedef struct CTitleTask {
    s32 link[4]; /* 0x0 */
    void **vtable; /* 0x10 */
    s32 unk14; /* 0x14 */
    s32 unk18; /* 0x18 */
    void *title; /* 0x1C */
    void *files; /* 0x20 */
} CTitleTask;
void *CLwTask_dtor(void *task, s16 flags);
void Title_dtor(void *self, s32 flags);
void TitleFiles_dtor(void *self, s32 flags);

/* Destructor of the title task. Deletes the title and its files; with flags above 0 the object itself too. */
CTitleTask *CTitleTask_dtor(CTitleTask *self, s32 flags) {
    if (self != NULL) {
        self->vtable = CTitleTask_vtable;
        if (self->title != NULL) {
            Title_dtor(self->title, 1);
            self->title = NULL;
        }
        if (self->files != NULL) {
            TitleFiles_dtor(self->files, 1);
            self->files = NULL;
        }
        CLwTask_dtor(self, 0);
        if (flags > 0) {
            __dl__FPv((s32) self);
        }
    }
    return self;
}
