/* game/menu/matchup_match_up_opponent__800F5C48.c: CMatchUpOpponentSelect_Release. Belongs to game/menu/matchup_match_up_opponent.c, kept apart because its declarations differ from its neighbours'. */
/* 800F5C48 size 0x198 proven: frees models */
#include "wb/menu.h"

typedef struct OpponentSelect {
    /* 0x0 */ u8 unk0_[0x8];
    /* 0x8 */ CTextPaneSet *paneSets;
    /* 0xC */ u8 unkC_[0x84];
    /* 0x90 */ void *models[17];
    /* 0xD4 */ void *posModels[17];
    /* 0x118 */ void *iconModels[15];
    /* 0x154 */ void *iconAnms[15];
    /* 0x190 */ void *anms[62];
    /* 0x288 */ u8 unk288_[0x260];
    /* 0x4E8 */ void *ridePreview;
    /* 0x4EC */ CButtonGuide *buttonGuide;
    /* 0x4F0 */ u8 unk4F0_[0x1C];
    /* 0x50C */ CNewMark *newMarks[15];
} OpponentSelect;

void *CTextPaneSet_dtor(CTextPaneSet *self, s32 destroy);
void __destroy_new_array(void *array, void *dtor);
void *CRidePreview_dtor(void *self, s32 destroy);
void *CButtonGuide_dtor(CButtonGuide *self, s32 destroy);
void *CNewMark_dtor(CNewMark *self, s32 destroy);

/* Frees everything the opponent select screen created: models, animations, NEW marks, text panes, the 3D
 * preview and the button help. The screen object itself stays. */
void CMatchUpOpponentSelect_Release(OpponentSelect *self) {
    s32 i;

    /* buttons and their layout models */
    for (i = 0; i < 17; i++) {
        if (self->models[i] != NULL) {
            Model_dtor(self->models[i], 1);
            self->models[i] = NULL;
        }
        if (self->posModels[i] != NULL) {
            Model_dtor(self->posModels[i], 1);
            self->posModels[i] = NULL;
        }
    }
    /* 15 buttons with four animations and the start button with two */
    for (i = 0; i < 62; i++) {
        if (self->anms[i] != NULL) {
            Anm_dtor(self->anms[i], 1);
            self->anms[i] = NULL;
        }
    }
    for (i = 0; i < 15; i++) {
        /* pictures of locked characters */
        if (self->iconModels[i] != NULL) {
            Model_dtor(self->iconModels[i], 1);
            self->iconModels[i] = NULL;
        }
        if (self->iconAnms[i] != NULL) {
            Anm_dtor(self->iconAnms[i], 1);
            self->iconAnms[i] = NULL;
        }
    }
    for (i = 0; i < 15; i++) {
        /* NEW marks */
        if (self->newMarks[i] != NULL) {
            CNewMark_dtor(self->newMarks[i], 1);
            self->newMarks[i] = NULL;
        }
    }
    /* shared parts of the screen */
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
