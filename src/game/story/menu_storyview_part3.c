/* game/story/menu_storyview_part3.c  0x800B8E58-0x800B90CC. File name and borders are suggestions; see docs/regions/story.md. */
#include "wb/story.h"


/* 800B8E58 size 0x1A0 tested: switches button anim by state; class name invented | live: off: the highlight stays although the cursor moves */
void Anm_Restart(void *anm);
void *Anm_GetObj(void *anm);
void Model_SetAnim(void *model, void *anmObj);

typedef struct StoryButtons {
    u8 unk0[0x4];
    void *models[(0x1C - 0x4) / 4]; /* 0x4 one per button first */
    void *anims[(0xA4 - 0x1C) / 4]; /* 0x1C six per button: two each for selected, idle and pressed */
    s32 buttonState[1]; /* 0xA4 */
} StoryButtons;

/* Changes the look of a button: 0 selected, 1 idle, 2 pressed. Every button has six animations, two per state;
 * both are restarted and attached to its model. */
void StoryView_SetButtonState(StoryButtons *self, s32 button, s32 state) {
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

/* 800B8FF8 size 0xD4 tested: tests end of the current button anim; class name invented | live: =0: menu waits on the decided button; back on: goes on */
s32 Anm_IsEnd(void *anm);

typedef struct ButtonView {
    u8 unk0[0x1C];
    void *anims[(0xA4 - 0x1C) / 4]; /* 6 per button */
    s32 buttonState[1];
} ButtonView;

/* Tells whether the animation for the present state of a button has ended (1) or still runs (0). Each button
 * has six animations, two per state. */
s32 StoryView_IsButtonAnimEnd(ButtonView *self, s32 button) {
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
