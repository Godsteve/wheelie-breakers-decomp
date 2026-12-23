/* game/race2/menu_main_menu_task__8008BC30.c: CMMenuTestTask_dtor. Belongs to game/race2/menu_main_menu_task.c, kept apart because its declarations differ from its neighbours'. */
/* 8008BC30 size 0x88 proven: CMMenuTestTask vtable+08 */
#include "wb/race2.h"

extern void *CMMenuTestTask_vtable[];
typedef struct CMMenuTestTask {
    s32 link[4]; /* 0x0 */
    void **vtable; /* 0x10 */
    s32 unk14; /* 0x14 */
    s32 unk18; /* 0x18 */
    void *menu; /* 0x1C */
} CMMenuTestTask;
void *CLwTask_dtor(void *task, s16 flags);
void MainMenu_dtor(void *self, s32 flags);

/* Destructor of the main menu task. Deletes the menu; with flags above 0 the object itself too. */
CMMenuTestTask *CMMenuTestTask_dtor(CMMenuTestTask *self, s32 flags) {
    if (self != NULL) {
        self->vtable = CMMenuTestTask_vtable;
        if (self->menu != NULL) {
            MainMenu_dtor(self->menu, 1);
            self->menu = NULL;
        }
        CLwTask_dtor(self, 0);
        if (flags > 0) {
            __dl__FPv((s32) self);
        }
    }
    return self;
}
