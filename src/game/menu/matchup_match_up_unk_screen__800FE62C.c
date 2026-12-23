/* game/menu/matchup_match_up_unk_screen__800FE62C.c: CMatchUpUnkScreen_Release. Belongs to game/menu/matchup_match_up_unk_screen.c, kept apart because its declarations differ from its neighbours'. */
/* 800FE62C size 0x118 guess: frees models, anims, preview, panes, button | live: not reached */
#include "wb/menu.h"

typedef struct MatchUpScreen {
    /* 0x0 */ u8 unk0_[0x8];
    /* 0x8 */ CTextPaneSet *paneSets;
    /* 0xC */ u8 unkC_[0x140];
    /* 0x14C */ void *models[6];
    /* 0x164 */ void *posModels[6];
    /* 0x17C */ void *anms[4];
    /* 0x18C */ u8 unk18C_[0x58];
    /* 0x1E4 */ void *ridePreview;
    /* 0x1E8 */ u8 unk1E8_[0x4];
    /* 0x1EC */ CButtonGuide *buttonGuide;
} MatchUpScreen;

void *CTextPaneSet_dtor(CTextPaneSet *self, s32 destroy);
void __destroy_new_array(void *array, void *dtor);
void *CRidePreview_dtor(void *self, s32 destroy);
void *CButtonGuide_dtor(CButtonGuide *self, s32 destroy);

/* Frees everything this match-up screen owns: models, animations, the 3D preview, text panes and the button
 * help. No code that creates this screen was found, so it is probably a left-over. */
void CMatchUpUnkScreen_Release(MatchUpScreen *self) {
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
    for (i = 0; i < 4; i++) {
        if (self->anms[i] != NULL) {
            Anm_dtor(self->anms[i], 1);
            self->anms[i] = NULL;
        }
    }
    /* shared parts of the screen */
    if (self->ridePreview != NULL) {
        CRidePreview_dtor(self->ridePreview, 1);
        self->ridePreview = NULL;
    }
    if (self->paneSets != NULL) {
        __destroy_new_array(self->paneSets, CTextPaneSet_dtor);
        self->paneSets = NULL;
    }
    if (self->buttonGuide != NULL) {
        CButtonGuide_dtor(self->buttonGuide, 1);
        self->buttonGuide = NULL;
    }
}
