/* game/menu/matchup_match_up_recipe_select_4p__8010BA78.c: CMatchUpRecipeSelect4P_PlayPanelAnim. Belongs to game/menu/matchup_match_up_recipe_select_4p.c, kept apart because its declarations differ from its neighbours'. */
/* 8010BA78 size 0x1C8 tested: kinds 0..4, first 8 anims of player a2 | live: called with 0/2/4: the recipe name panel lights up, goes dark, flashes; the OK panel does not change */
#include "wb/menu.h"

typedef struct CMatchUpRecipeSelect4P {
    u8 unk0[0x50];
    void *models[84];
    void *anims[64];        /* 0x1A0: 16 per player */
} CMatchUpRecipeSelect4P;

void Anm_Restart(void *anm);
void *Anm_GetObj(void *anm);
void Model_SetAnim(void *model, void *obj);

/* Starts an animation of the panel with the recipe name of one player. anim: 0 at the
 * start, when the choice is taken back and when the card list closes, 4 when the card list opens or the player is
 * ready, 2 is not started by this screen. Each one consists of two animations that run together. */
void CMatchUpRecipeSelect4P_PlayPanelAnim(CMatchUpRecipeSelect4P *self, s32 anim, s32 player) {
    /* number of the panel picture for each player; each player has 16 animations */
    s32 panels[4] = {0, 4, 8, 12};

    switch (anim) {
    case 0:
        Anm_Restart(self->anims[player * 16 + 0]);
        Model_SetAnim(self->models[panels[player]], Anm_GetObj(self->anims[player * 16 + 0]));
        Anm_Restart(self->anims[player * 16 + 1]);
        Model_SetAnim(self->models[panels[player]], Anm_GetObj(self->anims[player * 16 + 1]));
        break;
    case 2:
        Anm_Restart(self->anims[player * 16 + 2]);
        Model_SetAnim(self->models[panels[player]], Anm_GetObj(self->anims[player * 16 + 2]));
        Anm_Restart(self->anims[player * 16 + 3]);
        Model_SetAnim(self->models[panels[player]], Anm_GetObj(self->anims[player * 16 + 3]));
        break;
    case 4:
        Anm_Restart(self->anims[player * 16 + 4]);
        Model_SetAnim(self->models[panels[player]], Anm_GetObj(self->anims[player * 16 + 4]));
        Anm_Restart(self->anims[player * 16 + 5]);
        Model_SetAnim(self->models[panels[player]], Anm_GetObj(self->anims[player * 16 + 5]));
        break;
    }
}
