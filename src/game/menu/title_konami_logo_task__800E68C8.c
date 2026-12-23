/* game/menu/title_konami_logo_task__800E68C8.c: CKonamiLogo_dtor. Belongs to game/menu/title_konami_logo_task.c, kept apart because its declarations differ from its neighbours'. */
/* 800E68C8 size 0x74 proven: frees view */
#include "wb/menu.h"

typedef struct KonamiLogo {
    /* 0x0 */ void *menuCommon;
    /* 0x4 */ void *views[1];
} KonamiLogo;

void *CKonamiLogoView_dtor(void *self, s32 destroy);

/* Destructor of the KONAMI logo screen: deletes its view. destroy > 0 also frees the object itself. */
void *CKonamiLogo_dtor(KonamiLogo *self, s32 destroy) {
    s32 i;

    if (self != NULL) {
        for (i = 0; i < 1; i++) {
            if (self->views[i] != NULL) {
                CKonamiLogoView_dtor(self->views[i], 1);
                self->views[i] = NULL;
            }
        }
        if (destroy > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}
