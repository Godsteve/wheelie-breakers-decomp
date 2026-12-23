/* game/menu/menu_keyboard_task__800EE254.c: CKeybordTask_dtor. Belongs to game/menu/menu_keyboard_task.c, kept apart because its declarations differ from its neighbours'. */
/* 800EE254 size 0x88 proven: vtable slot +08 of RTTI class CKeybordTask */
#include "wb/menu.h"

extern void *__vt__CKeybordTask[];

typedef struct CKeybordTask {
    /* 0x0 */ u8 unk0_[0x10];
    /* 0x10 */ void **vtable;
    /* 0x14 */ u8 unk14_[0x8];
    /* 0x1C */ CKeybord *menu;
} CKeybordTask;

/* Destructor of the player name task: deletes the screen object. destroy > 0 also frees the object itself. */
void *CKeybordTask_dtor(CKeybordTask *self, s32 destroy) {
    if (self != NULL) {
        self->vtable = __vt__CKeybordTask;
        if (self->menu != NULL) {
            CKeybord_dtor(self->menu, 1);
            self->menu = NULL;
        }
        CLwTask_dtor(self, 0);
        if (destroy > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}
