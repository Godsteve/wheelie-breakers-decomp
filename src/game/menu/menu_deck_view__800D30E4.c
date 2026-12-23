/* game/menu/menu_deck_view__800D30E4.c: CDeckView_MoveButton. Belongs to game/menu/menu_deck_view.c, kept apart because its declarations differ from its neighbours'. */
/* 800D30E4 size 0xDC tested: like SelectButton, keeps other current anims | live: called 1: highlight goes from 3 to 1; off: highlight stays */
#include "wb/menu.h"

typedef struct DeckViewButton {
    /* 0x00 */ void *model;
    /* 0x04 */ Vec3f pos;
    /* 0x10 */ void *anims[2][3]; /* button and frame: select, leave, ? */
} DeckViewButton; /* size 0x28 */

typedef struct DeckView {
    /* 0x0000 */ void *menuData;
    /* 0x0004 */ u8 unk4[0x3200];
    /* 0x3204 */ DeckViewButton buttons[6];
    /* 0x32F4 */ u8 unk32F4[0xC4];
    /* 0x33B8 */ u8 unk33B8;
    /* 0x33B9 */ u8 mode;
    /* 0x33BA */ u8 unk33BA;
    /* 0x33BB */ u8 selectedButton;
    /* 0x33BC */ CDeckRecipe *recipe;
    /* 0x33C0 */ u8 unk33C0;
    /* 0x33C2 */ s16 destinyCard;
    /* 0x33C4 */ Vec3f scale;
    /* 0x33D0 */ void *res;
} DeckView;

void *Anm_GetObj(void *anim);
void Model_SetAnim(void *model, void *animObj);

/* Moves the highlight to another recipe button: the old button plays its leaving animation, the new one its
 * chosen animation. recipe is the deck whose name is shown. */
void CDeckView_MoveButton(DeckView *self, u8 index, CDeckRecipe *recipe) {
    DeckViewButton *button;
    s32 i;

    if (index < 6) {
        button = self->buttons;
        for (i = 0; i < 6; i++, button++) {
            Anm_Restart(button->anims[0][1]);
            Model_SetAnim(button->model, Anm_GetObj(button->anims[0][1]));
            /* only the button that was chosen before plays the frame leaving animation */
            if (self->selectedButton == i) {
                Anm_Restart(button->anims[1][1]);
                Model_SetAnim(button->model, Anm_GetObj(button->anims[1][1]));
            }
        }
        /* the new button */
        button = &self->buttons[index];
        Anm_Restart(button->anims[0][0]);
        Model_SetAnim(button->model, Anm_GetObj(button->anims[0][0]));
        Anm_Restart(button->anims[1][0]);
        Model_SetAnim(button->model, Anm_GetObj(button->anims[1][0]));
        self->recipe = recipe;
        self->selectedButton = index;
    }
}
