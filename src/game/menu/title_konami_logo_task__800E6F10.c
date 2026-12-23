/* game/menu/title_konami_logo_task__800E6F10.c: CKonamiLogoTask_dtor. Belongs to game/menu/title_konami_logo_task.c, kept apart because its declarations differ from its neighbours'. */
/* 800E6F10 size 0xA4 proven: vtable slot +08 of RTTI class CKonamiLogoTask */
#include "wb/menu.h"

extern void *__vt__CKonamiLogoTask[];

typedef struct CKonamiLogoTask {
    /* 0x0 */ u8 unk0_[0x10];
    /* 0x10 */ void **vtable;
    /* 0x14 */ u8 unk14_[0x8];
    /* 0x1C */ void *menu;
    /* 0x20 */ void *menuCommon;
} CKonamiLogoTask;

/* Destructor of the KONAMI logo task: deletes the logo and its file. destroy > 0 also frees the object itself. */
void *CKonamiLogoTask_dtor(CKonamiLogoTask *self, s32 destroy) {
    if (self != NULL) {
        self->vtable = __vt__CKonamiLogoTask;
        if (self->menu != NULL) {
            CKonamiLogo_dtor(self->menu, 1);
            self->menu = NULL;
        }
        if (self->menuCommon != NULL) {
            CKonamiLogoFile_dtor(self->menuCommon, 1);
            self->menuCommon = NULL;
        }
        CLwTask_dtor(self, 0);
        if (destroy > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}
