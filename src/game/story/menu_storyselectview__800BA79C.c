/* game/story/menu_storyselectview__800BA79C.c: StorySelectView_Start. Belongs to game/story/menu_storyselectview.c, kept apart because its declarations differ from its neighbours'. */
/* 800BA79C size 0x310 tested: binds texts by message id and starts the open anims; class name invented | live: off: buttons and texts missing */
#include "wb/story.h"

typedef struct Anm {
    u8 unk0[0x20];
    s32 frameCount;             /* 0x20 */
} Anm;
typedef struct SelectView {
    void *models[12];           /* 0x000 the first four are the buttons */
    void *layoutModels[12];     /* 0x030 */
    Anm *anims[24];             /* 0x060 six per button */
    void *res;                  /* 0x0C0 */
    StoryVec3 modelPos[11];     /* 0x0C4 */
    StoryVec3 guidePos;         /* 0x148 */
    u8 unk154[8];
    s32 buttonState[4];         /* 0x15C 0 selected, 1 not selected */
    s32 column;                 /* 0x16C */
    s32 row;                    /* 0x170 */
    s32 visible;                /* 0x174 */
    StoryVec3 textPos[13];      /* 0x178 */
    StoryVec3 textSize[13];     /* 0x214 */
    s32 fontSize[13];           /* 0x2B0 */
    s32 textAlign[12];          /* 0x2E4 */
    const char *texts[14];      /* 0x314 by stage number, 0 is not used */
} SelectView;
typedef struct SaveSlot {
    u8 unk0[0x98A];
    s16 stage;                  /* 0x98A */
} SaveSlot;
/* tables of this file, in their order (the compiler reaches them all from the first) */
s32 sAnmKind[6] = {2, 0, 2, 0, 2, 0};
char sAnmName[6][0x40] = {"m32_01", "m32_01", "m32_02", "m32_02", "m32_03", "m32_03"};
char sModelName[12][0x10] = {"m45", "m45", "m45", "m45", "m49", "m50", "m49", "m50", "m48", "m48", "m48", "Btn3A"};
char sNodeName[12][0x10] = {"Model6", "Model8", "Model7", "Model9", "Model8", "Model8", "Model9", "Model9", "Model10", "Model11", "Model12", "BtnHelp"};
s32 sTextFile[13] = {21, 21, 21, 21, 21, 21, 21, 21, 21, 21, 21, 21, 13};
s32 sTextGroup[13] = {0, 0, 1, 1, 1, 0, 0, 0, 0, 1, 0, 0, 3};
s32 sTextId[13] = {3088, 3022, 3001, 3002, 3003, 3091, 3057, 3042, 3061, 3006, 3068, 3083, 3045};
s32 sStageNumber[4][4] = {
    {1, 2, 3, 0},
    {4, 0, 5, 0},
    {6, 7, 8, 9},
    {10, 0, 11, 12},
};
s32 sStageFlagIndex[4][4] = {
    {1, 2, 3, 0},
    {4, 0, 5, 0},
    {6, 7, 8, 9},
    {10, 0, 11, 12},
};
s32 sStageFlagRow[8] = {0, 3, 3, 5, 5, 9, 9, 12};
s32 sStageFlag[12] = {1, 2, 4, 8, 16, 32, 64, 128, 256, 512, 1024, 2048};
extern void *gTextData;
extern void *gGameData;
s32 GameData_CheckFlag880(void *self, s32 flag);
SaveSlot *GameData_GetActiveSlot(void *self);
void StorySelectView_SetButtonState(SelectView *self, s32 button, s32 state);
void Anm_SetFrame(Anm *anm, f32 frame);
const char *TextData_GetText(void *self, s32 file, s32 group, s32 id);

/* Brings the stage selection to its starting state. It looks for the present stage of the save slot in a table
 * of 4 rows with 4 places, puts the cursor there and returns its column. */
s32 StorySelectView_Start(SelectView *self) {
    s32 i;
    s32 j;
    SaveSlot *slot;
    s32 stage;
    s32 isFound;
    void *textData;

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            if (sStageFlagIndex[i][j] != 0) {
                /* The answers are not used. */
                GameData_CheckFlag880(gGameData, sStageFlag[sStageFlagIndex[i][j] - 1]);
            }
        }
    }
    self->row = 0;
    {
        /* Stage numbers from 1; 0 is an empty place. */
        s32 stages[4][4] = {
            {1, 2, 3, 0},
            {4, 0, 5, 0},
            {6, 7, 8, 9},
            {10, 0, 11, 12},
        };

        slot = GameData_GetActiveSlot(gGameData);
        self->column = 0;
        stage = slot->stage;
        isFound = 0;
        for (i = 0; i < 4; i++) {
            for (j = 0; j < 4; j++) {
                /* The save slot counts from 0. */
                if (stage + 1 == stages[i][j]) {
                    isFound = 1;
                    break;
                }
                /* Not here: next place, and next row after four of them. */
                self->column = (self->column + 1) % 4;
            }
            if (isFound == 1) {
                break;
            }
            self->row++;
        }
    }
    for (i = 0; i < 4; i++) {
        /* All buttons start idle (1). */
        self->buttonState[i] = 1;
        StorySelectView_SetButtonState(self, i, 1);
    }
    StorySelectView_SetButtonState(self, self->column, 0);
    for (i = 0; i < 24; i++) {
        Anm_SetFrame(self->anims[i], self->anims[i]->frameCount);
    }
    textData = gTextData;
    if (textData != NULL) {
        /* Text 0 stays free, because the stage number is used as the index. */
        for (i = 0; i < 13; i++) {
            self->texts[i + 1] = TextData_GetText(textData, sTextFile[i], sTextGroup[i], sTextId[i]);
        }
    }
    self->visible = 1;
    return self->column;
}
