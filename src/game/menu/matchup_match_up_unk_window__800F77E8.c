/* game/menu/matchup_match_up_unk_window__800F77E8.c: CMatchUpUnkWindow_Release. Belongs to game/menu/matchup_match_up_unk_window.c, kept apart because its declarations differ from its neighbours'. */
/* 800F77E8 size 0x118 guess: frees 6x2 models, 5 anims, panes, preview, button | live: not reached */
#include "wb/menu.h"

typedef struct MatchUpWindow {
    /* 0x0 */ u8 unk0_[0x8];
    /* 0x8 */ CTextPaneSet *paneSets;
    /* 0xC */ u8 unkC_[0xE4];
    /* 0xF0 */ void *models[6];
    /* 0x108 */ void *posModels[6];
    /* 0x120 */ void *anms[5];
    /* 0x134 */ u8 unk134_[0x5C];
    /* 0x190 */ void *ridePreview;
    /* 0x194 */ u8 unk194_[0x4];
    /* 0x198 */ CButtonGuide *buttonGuide;
} MatchUpWindow;

void *CTextPaneSet_dtor(CTextPaneSet *self, s32 destroy);
void __destroy_new_array(void *array, void *dtor);
void *CRidePreview_dtor(void *self, s32 destroy);
void *CButtonGuide_dtor(CButtonGuide *self, s32 destroy);

/* Frees everything this match-up window owns: models, animations, text panes, the 3D preview and the button
 * help. No code that creates this window was found, so it is probably a left-over. */
void CMatchUpUnkWindow_Release(MatchUpWindow *self) {
    s32 i;

    /* pictures and the layout models that gave their places */
    for (i = 0; i < 6; i++) {
        if (self->models[i] != NULL) {
            Model_dtor(self->models[i], 1);
            self->models[i] = NULL;
        }
        if (self->posModels[i] != NULL) {
            Model_dtor(self->posModels[i], 1);
            self->posModels[i] = NULL;
        }
    }
    /* animations */
    for (i = 0; i < 5; i++) {
        if (self->anms[i] != NULL) {
            Anm_dtor(self->anms[i], 1);
            self->anms[i] = NULL;
        }
    }
    /* shared parts of the window */
    if (self->paneSets != NULL) {
        __destroy_new_array(self->paneSets, CTextPaneSet_dtor);
        self->paneSets = NULL;
    }
    if (self->ridePreview != NULL) {
        CRidePreview_dtor(self->ridePreview, 1);
        self->ridePreview = NULL;
    }
    if (self->buttonGuide != NULL) {
        CButtonGuide_dtor(self->buttonGuide, 1);
        self->buttonGuide = NULL;
    }
}
