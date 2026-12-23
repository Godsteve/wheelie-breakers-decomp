/* game/menu/menu_yes_no_window__800E78D0.c: CYesNoWindow_Release. Belongs to game/menu/menu_yes_no_window.c, kept apart because its declarations differ from its neighbours'. */
/* 800E78D0 size 0x158 proven: frees models */
#include "wb/menu.h"

typedef struct YesNoButton {
    /* 0x0 */ void *model;
    /* 0x4 */ Vec3f *pos;
    /* 0x8 */ void **anms;
    /* 0xC */ s32 anmCount;
} YesNoButton;

typedef struct YesNoPart {
    /* 0x0 */ void *model;
    /* 0x4 */ Vec3f *pos;
} YesNoPart;

typedef struct YesNoWindow {
    /* 0x0 */ YesNoPart parts[3];
    /* 0x18 */ YesNoButton buttons[2];
    /* 0x38 */ CTextPaneSet *paneSets;
    /* 0x3C */ u8 unk3C_[0x6C];
    /* 0xA8 */ void *res;
    /* 0xAC */ Vec3f scale;
    /* 0xB8 */ CButtonGuide *guideYesNo;
    /* 0xBC */ CButtonGuide *guideOk;
} YesNoWindow;

void *CTextPaneSet_dtor(CTextPaneSet *self, s32 destroy);
void __destroy_new_array(void *array, void *dtor);
void *CButtonGuide_dtor(CButtonGuide *self, s32 destroy);
void operator_delete_array(void *p);

/* Frees all parts of the Yes/No window: window parts, both buttons with their animations, text panes, archive
 * and both button guides. */
void CYesNoWindow_Release(YesNoWindow *self) {
    YesNoButton *button;
    s32 k;
    s32 i;
    s32 j;

    /* window and the two plates */
    for (k = 0; k < 3; k++) {
        if (self->parts[k].model != NULL) {
            Model_dtor(self->parts[k].model, 1);
            self->parts[k].model = NULL;
        }
    }
    /* Yes and No button */
    for (i = 0; i < 2; i++) {

        button = &self->buttons[i];
        if (button->model != NULL) {
            Model_dtor(button->model, 1);
            button->model = NULL;
        }
        for (j = 0; j < button->anmCount; j++) {
            if (button->anms[j] != NULL) {
                Anm_dtor(button->anms[j], 1);
                button->anms[j] = NULL;
            }
        }
        if (button->anms != NULL) {
            operator_delete_array(button->anms);
            button->anms = NULL;
        }
    }
    if (self->paneSets != NULL) {
        __destroy_new_array(self->paneSets, CTextPaneSet_dtor);
        self->paneSets = NULL;
    }
    if (self->res != NULL) {
        G3dResource_dtor(self->res, 1);
        self->res = NULL;
    }
    if (self->guideYesNo != NULL) {
        CButtonGuide_dtor(self->guideYesNo, 1);
        self->guideYesNo = NULL;
    }
    if (self->guideOk != NULL) {
        CButtonGuide_dtor(self->guideOk, 1);
        self->guideOk = NULL;
    }
}
