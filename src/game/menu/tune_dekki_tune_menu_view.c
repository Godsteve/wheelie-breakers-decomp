/* game/menu/tune_dekki_tune_menu_view.c  0x800D5008-0x800D5128. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

void CDekkiTuneMenuView_ctor(void);

/* 800D5008 size 0x4 guess: empty function called right after new | live: ran only where expected */
void CDekkiTuneMenuView_ctor(void) {

}

/* 800D500C size 0x11C tested: deletes 5 button model pairs, 30 anims | live: off: object not taken apart */
typedef struct TuneMenuView {
    /* 0x000 */ void *buttonModels[5];
    /* 0x014 */ void *iconModels[5];
    /* 0x028 */ void *anims[5 * 6];
    /* 0x0A0 */ void *res;
    /* 0x0A4 */ u8 unkA4[0x1D8];
    /* 0x27C */ CButtonGuide *buttonGuide;
    /* 0x280 */ CNewMark *newMark;
    /* 0x284 */ u8 hasNewCard;
} TuneMenuView;

void G3dResource_dtor(void *self, s32 flag);
void *CButtonGuide_dtor(CButtonGuide *self, s32 flag);
void __dl__FPv(void *ptr);

/* Destructor of the view of the deck tuning menu: frees the five button models, five layout models
 * (iconModels), 30 animations, archive, button guide and NEW mark. flag > 0 also frees the object itself. */
TuneMenuView *CDekkiTuneMenuView_dtor(TuneMenuView *self, s32 flag) {
    s32 i;

    if (self != NULL) {
        /* five menu buttons */
        for (i = 0; i < 5; i++) {
            if (self->buttonModels[i] != NULL) {
                Model_dtor(self->buttonModels[i], 1);
                self->buttonModels[i] = NULL;
            }
            if (self->iconModels[i] != NULL) {
                Model_dtor(self->iconModels[i], 1);
                self->iconModels[i] = NULL;
            }
        }
        /* six animations for each button */
        for (i = 0; i < 30; i++) {
            if (self->anims[i] != NULL) {
                Anm_dtor(self->anims[i], 1);
                self->anims[i] = NULL;
            }
        }
        if (self->res != NULL) {
            G3dResource_dtor(self->res, 1);
            self->res = NULL;
        }
        if (self->buttonGuide != NULL) {
            CButtonGuide_dtor(self->buttonGuide, 1);
            self->buttonGuide = NULL;
        }
        if (self->newMark != NULL) {
            CNewMark_dtor(self->newMark, 1);
            self->newMark = NULL;
        }
        if (flag > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}
