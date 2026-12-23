/* game/menu/menu_keyboard_task_part3.c  0x800EE1F0-0x800EE254. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

s32 CKeybord_GetResult(CKeybord *self);

/* 800EE1F0 size 0x8 proven: returns +10 */
s32 CKeybord_GetResult(CKeybord *self) {
    return self->result;
}

/* 800EE1F8 size 0x5C proven: writes RTTI vtable of CKeybordTask */
extern void *__vt__CKeybordTask[];

typedef struct CKeybordTask {
    /* 0x0 */ u8 unk0_[0x10];
    /* 0x10 */ void **vtable;
    /* 0x14 */ s32 child;
    /* 0x18 */ u8 unk18_[0x4];
    /* 0x1C */ s32 menu;
    /* 0x20 */ s32 menuCommon;
    /* 0x24 */ s8 unk24;
} CKeybordTask;

/* Constructor of the task for typing the player name. isNewProfile tells that a new profile is being made (then
 * other screens follow). */
void *CKeybordTask_ctor(CKeybordTask *self, s32 priority, s8 isNewProfile) {
    CLwTask_ctor((CLwTask *) self, priority);
    self->unk24 = isNewProfile;
    self->vtable = __vt__CKeybordTask;
    self->menu = 0;
    self->menuCommon = 0;
    self->child = 0;
    return self;
}
