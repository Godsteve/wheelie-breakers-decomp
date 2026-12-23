/* game/story/menu_grandprixview_part3.c  0x800C1ACC-0x800C1D58. File name and borders are suggestions; see docs/regions/story.md. */
#include "wb/story.h"

void GrandprixView_sinit(void);
extern StoryVec3 lbl_802A6AA0;

/* 800C1ACC size 0x194 tested: switches button anim by state; class name invented | live: off: the highlight stays although the cursor moves */
void Anm_Restart(void *anm);
void *Anm_GetObj(void *anm);
void Model_SetAnim(void *model, void *anmObj);

typedef struct GrandprixButtons {
    void *models[(0x1A8 - 0x0) / 4]; /* 0x0 one per button first */
    void *anims[(0x490 - 0x1A8) / 4]; /* 0x1A8 six per button: two each for selected, idle and pressed */
    s32 buttonState[1]; /* 0x490 */
} GrandprixButtons;

/* Changes the look of a button: 0 selected, 1 idle, 2 pressed. Every button has six animations, two per state;
 * both are restarted and attached to its model. */
void GrandprixView_SetButtonState(GrandprixButtons *self, s32 button, s32 state) {
    void **anim;

    switch (state) {
    /* Selected. */
    case 0:
        self->buttonState[button] = 0;
        anim = &self->anims[button * 6];
        Anm_Restart(*anim);
        Model_SetAnim(self->models[button], Anm_GetObj(*anim));
        anim = &self->anims[button * 6 + 1];
        Anm_Restart(*anim);
        Model_SetAnim(self->models[button], Anm_GetObj(*anim));
        break;
    /* Idle. */
    case 1:
        anim = &self->anims[button * 6 + 2];
        self->buttonState[button] = 1;
        Anm_Restart(*anim);
        Model_SetAnim(self->models[button], Anm_GetObj(*anim));
        anim = &self->anims[button * 6 + 3];
        Anm_Restart(*anim);
        Model_SetAnim(self->models[button], Anm_GetObj(*anim));
        break;
    /* Pressed. */
    case 2:
        anim = &self->anims[button * 6 + 4];
        self->buttonState[button] = 2;
        Anm_Restart(*anim);
        Model_SetAnim(self->models[button], Anm_GetObj(*anim));
        anim = &self->anims[button * 6 + 5];
        Anm_Restart(*anim);
        Model_SetAnim(self->models[button], Anm_GetObj(*anim));
        break;
    }
}

/* 800C1C60 size 0xD4 tested: tests end of the current button anim; class name invented | live: =0: menu waits on the decided button; back on: goes on */
s32 Anm_IsEnd(void *anm);

typedef struct ButtonView {
    u8 unk0[0x1A8];
    void *anims[(0x490 - 0x1A8) / 4]; /* 6 per button */
    s32 buttonState[1];
} ButtonView;

/* Tells whether the animation for the present state of a button has ended (1) or still runs (0). Each button
 * has six animations, two per state. */
s32 GrandprixView_IsButtonAnimEnd(ButtonView *self, s32 button) {
    s32 isEnd = 0;

    switch (self->buttonState[button]) {
    case 0:
        isEnd = Anm_IsEnd(self->anims[button * 6]);
        break;
    case 1:
        isEnd = Anm_IsEnd(self->anims[button * 6 + 2]);
        break;
    case 2:
        /* Pressed: both are asked, but only the second answer counts. */
        Anm_IsEnd(self->anims[button * 6 + 4]);
        isEnd = Anm_IsEnd(self->anims[button * 6 + 5]);
        break;
    }
    return isEnd;
}

/* 800C1D34 size 0x24 proven: static init of vec3 802A6AA0 (-20,0.5,-10) */
/* Runs at program start and sets a constant offset vector of the Grand Prix menu. */
void GrandprixView_sinit(void) {
    lbl_802A6AA0.x = -20.0f;
    lbl_802A6AA0.y = 0.5f;
    lbl_802A6AA0.z = -10.0f;
}
