/* game/menu/matchup_match_up_recipe_select_4p__8010BC40.c: CMatchUpRecipeSelect4P_PlayDecideAnim. Belongs to game/menu/matchup_match_up_recipe_select_4p.c, kept apart because its declarations differ from its neighbours'. */
/* 8010BC40 size 0x1CC tested: kinds 8..c, last 8 anims of player a2 | live: called with 8/10/12: the OK panel under the recipe turns red, dark, grey-white; the recipe panel does not change */
#include "wb/menu.h"

typedef struct CMatchUpRecipeSelect4P {
    u8 unk0[0x50];
    void *models[84];
    void *anims[64];        /* 0x1A0: 16 per player */
} CMatchUpRecipeSelect4P;

void Anm_Restart(void *anm);
void *Anm_GetObj(void *anm);
void Model_SetAnim(void *model, void *obj);

/* Starts an animation of the panel with the message text (choosing or ready) of one player. anim: 10 at the start
 * and when the choice is taken back, 12 when the player is ready, 8 is not started by this
 * screen. Each one consists of two animations that run together. */
void CMatchUpRecipeSelect4P_PlayDecideAnim(CMatchUpRecipeSelect4P *self, s32 anim, s32 player) {
    /* number of the panel picture for each player; each player has 16 animations */
    s32 panels[4] = {2, 6, 10, 14};

    switch (anim) {
    case 8:
        Anm_Restart(self->anims[player * 16 + 8]);
        Model_SetAnim(self->models[panels[player]], Anm_GetObj(self->anims[player * 16 + 8]));
        Anm_Restart(self->anims[player * 16 + 9]);
        Model_SetAnim(self->models[panels[player]], Anm_GetObj(self->anims[player * 16 + 9]));
        break;
    case 10:
        Anm_Restart(self->anims[player * 16 + 10]);
        Model_SetAnim(self->models[panels[player]], Anm_GetObj(self->anims[player * 16 + 10]));
        Anm_Restart(self->anims[player * 16 + 11]);
        Model_SetAnim(self->models[panels[player]], Anm_GetObj(self->anims[player * 16 + 11]));
        break;
    case 12:
        Anm_Restart(self->anims[player * 16 + 12]);
        Model_SetAnim(self->models[panels[player]], Anm_GetObj(self->anims[player * 16 + 12]));
        Anm_Restart(self->anims[player * 16 + 13]);
        Model_SetAnim(self->models[panels[player]], Anm_GetObj(self->anims[player * 16 + 13]));
        break;
    }
}
