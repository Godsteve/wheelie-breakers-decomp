/* game/story/menu_storyinterview__800BD88C.c: StoryInterView_Start. Belongs to game/story/menu_storyinterview.c, kept apart because its declarations differ from its neighbours'. */
/* 800BD88C size 0x138 tested: binds texts by message id and starts the open anims; class name invented | live: off: buttons and texts missing */
#include "wb/story.h"

extern void *gTextData;
void *TextData_GetText(void *self, s32 file, s32 group, s32 index);
void *Anm_GetObj(void *anm);
void Anm_Restart(void *anm);
void Model_SetAnim(void *model, void *animObj);
extern void *gMenuData;
void MenuData_SetHelpText(void *self, void *text);
void Anm_SetFrame(void *anm, f32 frame);

#ifndef ANMOBJ_STRUCT
#define ANMOBJ_STRUCT
typedef struct AnmObj {
    u8 unk0[0x20];
    s32 lastFrame; /* 0x20 */
} AnmObj;
#endif
extern s32 lbl_8026D1B0[6];
extern s32 lbl_802A6A70[6];
extern s32 lbl_8026D1C8[6];

typedef struct StoryInterView {
    void *textPanes;
    void *models[26];   /* 0x004 */
    AnmObj *anims[6];   /* 0x06C: two per button, on and off */
    u8 unk84[0xA8];
    s32 buttonState[3]; /* 0x12C: 0 selected, 1 not */
    s32 cursor;         /* 0x138 */
    s32 ready;          /* 0x13C */
    u8 unk140[0xC0];
    void *texts[6];     /* 0x200: 3-5 are the help lines */
} StoryInterView;

/* Brings the intermission menu to its starting state with the cursor on the first button and loads the button
 * names and help lines. */
void StoryInterView_Start(StoryInterView *self) {
    void *textData;
    s32 i;

    for (i = 0; i < 3; i++) {
        /* All buttons idle, the first one selected. */
        self->buttonState[i] = 1;
    }
    self->buttonState[self->cursor = 0] = 0;
    Anm_Restart(self->anims[0]);
    Model_SetAnim(self->models[0], Anm_GetObj(self->anims[0]));
    for (i = 0; i < 6; i++) {
        /* Jump to the last frame, so no change of state is seen when the screen opens. */
        Anm_SetFrame(self->anims[i], self->anims[i]->lastFrame);
    }
    textData = gTextData;
    if (textData != NULL) {
        s32 i;

        for (i = 0; i < 6; i++) {
            self->texts[i] = TextData_GetText(textData, lbl_8026D1B0[i], lbl_802A6A70[i], lbl_8026D1C8[i]);
        }
    }
    /* Texts 0 to 2 are the button names, 3 to 5 the help lines. */
    MenuData_SetHelpText(gMenuData, self->texts[self->cursor + 3]);
    self->ready = 1;
}
