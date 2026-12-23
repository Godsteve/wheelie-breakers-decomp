/* game/race2/menu_strap_menu_task__80097370.c: CStrapMenuTask_dtor. Belongs to game/race2/menu_strap_menu_task.c, kept apart because its declarations differ from its neighbours'. */
/* 80097370 size 0xA4 proven: vtable+08 */
#include "wb/race2.h"

extern void *CStrapMenuTask_vtable[];
typedef struct CStrapMenuTask {
    s32 link[4]; /* 0x0 */
    void **vtable; /* 0x10 */
    s32 unk14; /* 0x14 */
    s32 unk18; /* 0x18 */
    void *menu; /* 0x1C */
    void *files; /* 0x20 */
} CStrapMenuTask;
void *CLwTask_dtor(void *task, s16 flags);
void *StrapMenu_dtor(void *self, s32 flags);
void StrapFiles_dtor(void *self, s32 flags);

/* Destructor of the wrist strap task. Deletes the screen and its files; with flags above 0 the object itself
 * too. */
CStrapMenuTask *CStrapMenuTask_dtor(CStrapMenuTask *self, s32 flags) {
    if (self != NULL) {
        self->vtable = CStrapMenuTask_vtable;
        if (self->menu != NULL) {
            StrapMenu_dtor(self->menu, 1);
            self->menu = NULL;
        }
        if (self->files != NULL) {
            StrapFiles_dtor(self->files, 1);
            self->files = NULL;
        }
        CLwTask_dtor(self, 0);
        if (flags > 0) {
            __dl__FPv((s32) self);
        }
    }
    return self;
}
