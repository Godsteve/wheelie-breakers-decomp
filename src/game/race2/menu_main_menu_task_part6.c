/* game/race2/menu_main_menu_task_part6.c  0x8008BBD4-0x8008BC30. File name and borders are suggestions; see docs/regions/race2.md. */
#include "wb/race2.h"

s32 MainMenu_GetCursor(void *arg0);
u8 MainMenu_IsDecided(void *arg0);

/* 8008BBD4 size 0x8 proven: getter */
s32 MainMenu_GetCursor(void *arg0) {
    return M2C_FIELD(arg0, s32 *, 0xC);
}

/* 8008BBDC size 0x8 likely: getter of decided flag | live: ran only where expected */
u8 MainMenu_IsDecided(void *arg0) {
    return M2C_FIELD(arg0, u8 *, 0x30);
}

/* 8008BBE4 size 0x4C proven: installs vtable of RTTI CMMenuTestTask */
extern void *CMMenuTestTask_vtable[];
typedef struct CMMenuTestTask {
    s32 link[4]; /* 0x0 */
    void **vtable; /* 0x10 */
    void *next; /* 0x14 */
    s32 unk18; /* 0x18 */
    void *menu; /* 0x1C */
    MenuData *menuData; /* 0x20 */
} CMMenuTestTask;
void *CLwTask_ctor(void *task, s32 priority);

/* Constructor of the main menu task. */
CMMenuTestTask *CMMenuTestTask_ctor(CMMenuTestTask *self, s32 priority) {
    CLwTask_ctor(self, priority);
    self->vtable = CMMenuTestTask_vtable;
    self->menu = NULL;
    self->menuData = NULL;
    self->next = NULL;
    return self;
}
