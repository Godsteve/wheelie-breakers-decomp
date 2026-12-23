/* game/menu/menu_deck_view__800D2FDC.c: CDeckView_SelectButton. Belongs to game/menu/menu_deck_view.c, kept apart because its declarations differ from its neighbours'. */
/* 800D2FDC size 0x108 tested: resets button anims, highlights a1 | live: called 3: button 3 highlighted; off at opening: no highlight */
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

typedef struct Anm {
    u8 unk0[0x20];
    s32 length;                 /* 0x20 */
} Anm;
void Anm_Restart(Anm *self);
void *Anm_GetObj(Anm *self);
void Anm_SetFrame(Anm *self, f32 frame);
void Model_SetAnim(void *model, void *animObj);

/* Highlights one of the six recipe buttons and resets all others at once. recipe is the deck whose name is
 * shown. CDeckView_MoveButton does the same with a leaving animation. */
void CDeckView_SelectButton(DeckView *self, u8 button, CDeckRecipe *recipe) {
    s32 i;
    DeckViewButton *selected;

    if (button < 6) {
        /* put every button in the "not chosen" state; the frame animation jumps to its end */
        for (i = 0; i < 6; i++) {
            DeckViewButton *other = &self->buttons[i];

            Anm_Restart(other->anims[0][1]);
            Model_SetAnim(other->model, Anm_GetObj(other->anims[0][1]));
            Anm_SetFrame(other->anims[1][1], ((Anm *)other->anims[1][1])->length);
            Model_SetAnim(other->model, Anm_GetObj(other->anims[1][1]));
        }
        /* then play the "chosen" animations of the new button */
        selected = &self->buttons[button];
        Anm_Restart(selected->anims[0][0]);
        Model_SetAnim(selected->model, Anm_GetObj(selected->anims[0][0]));
        Anm_Restart(selected->anims[1][0]);
        Model_SetAnim(selected->model, Anm_GetObj(selected->anims[1][0]));
        self->recipe = recipe;
        self->selectedButton = button;
    }
}
