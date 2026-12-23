/* game/story/menu_tutorialmenuview__800BFF8C.c: TutorialMenuView_Start. Belongs to game/story/menu_tutorialmenuview.c, kept apart because its declarations differ from its neighbours'. */
/* 800BFF8C size 0x190 tested: binds texts by message id and starts the open anims; class name invented | live: off: buttons and texts missing */
#include "wb/story.h"

typedef struct Anm {
    u8 unk0[0x20];
    s32 frameCount;             /* 0x20 */
} Anm;
typedef struct TutorialView {
    void *models[7];            /* 0x000 the first three are the buttons */
    void *layoutModels[7];      /* 0x01C */
    Anm *anims[6];              /* 0x038 two per button */
    void *res;                  /* 0x050 */
    StoryVec3 modelPos[6];      /* 0x054 */
    StoryVec3 guidePos;         /* 0x09C */
    u8 unkA8[8];
    s32 buttonState[3];         /* 0x0B0 0 selected, 1 not selected */
    s32 cursor;                 /* 0x0BC */
    s32 visible;                /* 0x0C0 */
    StoryVec3 textPos[6];       /* 0x0C4 */
    StoryVec3 textSize[6];      /* 0x10C */
    s32 fontSize[6];            /* 0x154 */
    s32 textAlign[6];           /* 0x16C */
    const char *texts[6];       /* 0x184 the last three are the help lines */
    u8 isDone[4];               /* 0x19C */
} TutorialView;
typedef struct SaveSlot {
    u8 unk0[0x8A4];
    u32 tutorialsDone;          /* 0x8A4 one bit per tutorial */
} SaveSlot;
extern void *gTextData;
extern void *gGameData;
extern void *gMenuData;
extern s32 lbl_8026E528[6];     /* text file of each line */
extern s32 lbl_802A6A88[6];     /* text group of each line */
extern s32 lbl_8026E540[6];     /* text number of each line */
void Anm_Restart(Anm *anm);
void *Anm_GetObj(Anm *anm);
void Anm_SetFrame(Anm *anm, f32 frame);
void Model_SetAnim(void *model, void *animObj);
const char *TextData_GetText(void *self, s32 file, s32 group, s32 id);
SaveSlot *GameData_GetActiveSlot(void *self);
void MenuData_SetHelpText(void *self, const char *text);

/* Brings the tutorial menu to its starting state: cursor on the first button, texts, and which tutorials are
 * already done. */
void TutorialMenuView_Start(TutorialView *self) {
    s32 i;
    void *textData;
    s32 k;
    u32 done;

    for (i = 0; i < 3; i++) {
        /* All buttons idle, the first one selected. */
        self->buttonState[i] = 1;
    }
    self->cursor = 0;
    self->buttonState[self->cursor] = 0;
    Anm_Restart(self->anims[0]);
    Model_SetAnim(self->models[0], Anm_GetObj(self->anims[0]));
    for (i = 0; i < 6; i++) {
        /* Jump to the last frame, so no change of state is seen when the screen opens. */
        Anm_SetFrame(self->anims[i], self->anims[i]->frameCount);
    }
    textData = gTextData;
    if (textData != NULL) {
        /* Texts 0 to 2 are the button names, 3 to 5 the help lines. */
        for (k = 0; k < 6; k++) {
            self->texts[k] = TextData_GetText(textData, lbl_8026E528[k], lbl_802A6A88[k], lbl_8026E540[k]);
        }
    }
    self->isDone[0] = 0;
    self->isDone[1] = 0;
    self->isDone[2] = 0;
    /* One bit per finished tutorial. */
    done = GameData_GetActiveSlot(gGameData)->tutorialsDone;
    if ((done & 1) == 1) {
        self->isDone[0] = 1;
    }
    if ((done & 2) == 2) {
        self->isDone[1] = 1;
    }
    if ((done & 4) == 4) {
        self->isDone[2] = 1;
    }
    MenuData_SetHelpText(gMenuData, self->texts[self->cursor + 3]);
    self->visible = 1;
}
