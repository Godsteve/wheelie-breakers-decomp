/* game/menu/matchup_match_up_recipe_select_4p__8010A860.c: CMatchUpRecipeSelect4P_Release. Belongs to game/menu/matchup_match_up_recipe_select_4p.c, kept apart because its declarations differ from its neighbours'. */
/* 8010A860 size 0x1B0 proven: frees models, card thumbs */
#include "wb/menu.h"

#pragma cplusplus on
extern "C" {
void *Anm_dtor(void *self, s32 mode);
void *Model_dtor(void *self, s32 mode);
void *G3dResource_dtor(void *self, s32 mode);
void operator_delete_array(void *array);
void *CTextPaneSet_dtor(CTextPaneSet *self, s32 mode);
void __destroy_new_array(void *array, void *(*dtor)(CTextPaneSet *, s32));

void *CButtonGuide_dtor(CButtonGuide *self, s32 mode);
void *CCardThumb_dtor(CCardThumb *self, s32 mode);

typedef struct CMatchUpRecipeSelect4P {
    s32 unk0;
    CTextPaneSet *textPanes;
    u8 unk8[0x30];
    s32 recipe[6];                  /* 0x38: one per player */
    void *models[22];               /* 0x50 */
    void *models2[62];              /* 0xA8 */
    void *anims[64];                /* 0x1A0: 16 per player */
    void *arrowAnims[4];            /* 0x2A0 */
    CCardThumb *thumbs[4][25];      /* 0x2B0 */
    u8 unk440[0x360];
    s32 playerCount;                /* 0x7A0 */
    u8 unk7A4[0x460];
    CDeckRecipe *recipes[4][32];    /* 0xC04 */
    u8 unkE04[0x14];
    CButtonGuide *guide;            /* 0xE18 */
} CMatchUpRecipeSelect4P;

/* Frees everything the four player recipe select screen created: models, animations, card pictures, text panes
 * and button help. The screen object itself stays. */
void CMatchUpRecipeSelect4P_Release(CMatchUpRecipeSelect4P *self) {

    /* pictures */
    for (s32 i = 0; i < 22; i++) {
        if ((s32)self->models[i] != 0) {
            Model_dtor(self->models[i], 1);
            self->models[i] = NULL;
        }
    }
    /* layout models that gave the places */
    for (s32 i = 0; i < 62; i++) {
        if ((s32)self->models2[i] != 0) {
            Model_dtor(self->models2[i], 1);
            self->models2[i] = NULL;
        }
    }
    /* 16 animations for each player */
    for (s32 i = 0; i < 64; i++) {
        if ((s32)self->anims[i] != 0) {
            Anm_dtor(self->anims[i], 1);
            self->anims[i] = NULL;
        }
    }
    /* controller number pictures */
    for (s32 i = 0; i < 4; i++) {
        if ((s32)self->arrowAnims[i] != 0) {
            Anm_dtor(self->arrowAnims[i], 1);
            self->arrowAnims[i] = NULL;
        }
    }
    for (s32 i = 0; i < self->playerCount; i++) {
        /* card pictures of the recipe at the cursor of each player */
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
