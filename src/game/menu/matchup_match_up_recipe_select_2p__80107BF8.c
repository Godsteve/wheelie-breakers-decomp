/* game/menu/matchup_match_up_recipe_select_2p__80107BF8.c: CMatchUpRecipeSelect2P_Release. Belongs to game/menu/matchup_match_up_recipe_select_2p.c, kept apart because its declarations differ from its neighbours'. */
/* 80107BF8 size 0x150 proven: frees models, card thumbs */
#include "wb/menu.h"

#pragma cplusplus on
extern "C" {
void *Anm_dtor(void *self, s32 mode);
void *Model_dtor(void *self, s32 mode);
void *CButtonGuide_dtor(CButtonGuide *self, s32 mode);
void *CTextPaneSet_dtor(CTextPaneSet *self, s32 mode);
void __destroy_new_array(void *array, void *(*dtor)(CTextPaneSet *, s32));
void *CCardThumb_dtor(CCardThumb *self, s32 mode);

typedef struct CMatchUpRecipeSelect2P {
    u8 unk0[8];
    CTextPaneSet *textPanes;
    u8 unkC[0x28];
    s32 recipe[2];              /* 0x34 */
    u8 unk3C[8];
    void *models[10];           /* 0x44 */
    void *models2[10];          /* 0x6C */
    u8 unk94[0x58];
    void *anims[16];            /* 0xEC */
    CCardThumb *thumbs[2][25];  /* 0x12C */
    u8 unk1F4[0x270];
    CDeckRecipe *recipes[2][25];  /* 0x464 */
    CButtonGuide *guide;        /* 0x52C */
} CMatchUpRecipeSelect2P;

/* Frees everything the two player recipe select screen created: models, animations, card pictures, text panes
 * and button help. The screen object itself stays. */
void CMatchUpRecipeSelect2P_Release(CMatchUpRecipeSelect2P *self) {

    /* pictures and layout models (only the first 10 of the 32 layout models are freed here) */
    for (s32 i = 0; i < 10; i++) {
        if ((s32)self->models[i] != 0) {
            Model_dtor(self->models[i], 1);
            self->models[i] = NULL;
        }
        if ((s32)self->models2[i] != 0) {
            Model_dtor(self->models2[i], 1);
            self->models2[i] = NULL;
        }
    }
    /* animations */
    for (s32 i = 0; i < 16; i++) {
        if ((s32)self->anims[i] != 0) {
            Anm_dtor(self->anims[i], 1);
            self->anims[i] = NULL;
        }
    }
    for (s32 i = 0; i < 2; i++) {
        /* card pictures of the recipe each player has chosen */
        for (s32 card = 0; card < self->recipes[i][self->recipe[i]]->count; card++) {
            if ((s32)self->thumbs[i][card] != 0) {
                CCardThumb_dtor(self->thumbs[i][card], 1);
                self->thumbs[i][card] = NULL;
            }
        }
    }
    /* shared parts of the screen */
    if (self->textPanes != NULL) {
        __destroy_new_array(self->textPanes, CTextPaneSet_dtor);
        self->textPanes = NULL;
    }
    if (self->guide != NULL) {
        CButtonGuide_dtor(self->guide, 1);
        self->guide = NULL;
    }
}
}
#pragma cplusplus reset
