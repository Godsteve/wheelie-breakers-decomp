/* game/menu/tune_dwhell_tune_menu__800DC804.c: CDwhellTuneMenuView_dtor. Belongs to game/menu/tune_dwhell_tune_menu.c, kept apart because its declarations differ from its neighbours'. */
/* 800DC804 size 0xE4 tested: frees 3+3 models, 4 anims | live: once with (object,1) from CDwhellTuneMenu_Release when leaving the Duel Runner tune-up */
#include "wb/menu.h"

typedef struct DwhellTuneMenuView {
    /* 0x00 */ void *buttonModels[3];
    /* 0x0C */ void *iconModels[3];
    /* 0x18 */ void *anims[4];
    /* 0x28 */ void *res;
} DwhellTuneMenuView;

void G3dResource_dtor(void *self, s32 flag);
void __dl__FPv(void *ptr);

/* Destructor of the view of the Duel Runner tuning menu: frees the three models (two buttons and the help
 * picture), three layout models (iconModels), four animations and the archive. flag > 0 also frees the object
 * itself. */
DwhellTuneMenuView *CDwhellTuneMenuView_dtor(DwhellTuneMenuView *self, s32 flag) {
    s32 i;

    if (self != NULL) {
        for (i = 0; i < 3; i++) {
            if (self->buttonModels[i] != NULL) {
                Model_dtor(self->buttonModels[i], 1);
                self->buttonModels[i] = NULL;
            }
            if (self->iconModels[i] != NULL) {
                Model_dtor(self->iconModels[i], 1);
                self->iconModels[i] = NULL;
            }
        }
        for (i = 0; i < 4; i++) {
            if (self->anims[i] != NULL) {
                Anm_dtor(self->anims[i], 1);
                self->anims[i] = NULL;
            }
        }
        if (self->res != NULL) {
            G3dResource_dtor(self->res, 1);
            self->res = NULL;
        }
        if (flag > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}
