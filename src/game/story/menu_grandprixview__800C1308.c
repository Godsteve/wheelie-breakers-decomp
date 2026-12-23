/* game/story/menu_grandprixview__800C1308.c: GrandprixView_Start. Belongs to game/story/menu_grandprixview.c, kept apart because its declarations differ from its neighbours'. */
/* 800C1308 size 0x2DC tested: binds texts by message id and starts the open anims; class name invented | live: off: buttons and texts missing */
#include "wb/story.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
extern "C" {
typedef struct Anm {
    u8 unk0[0x20];
    s32 frameCount;             /* 0x20 */
} Anm;
typedef struct CupView {
    void *models[53];           /* 0x000 the first four are the buttons */
    void *layoutModels[53];     /* 0x0D4 */
    Anm *anims[24];             /* 0x1A8 six per button */
    void *res;                  /* 0x208 */
    StoryVec3 modelPos[52];     /* 0x20C */
    StoryVec3 guidePos;         /* 0x47C */
    u8 unk488[8];
    s32 buttonState[4];         /* 0x490 0 selected, 1 not selected */
    s32 cursor;                 /* 0x4A0 */
    s32 visible;                /* 0x4A4 */
    StoryVec3 textPos[8];       /* 0x4A8 */
    StoryVec3 textSize[8];      /* 0x508 */
    s32 fontSize[8];            /* 0x568 */
    s32 textAlign[8];           /* 0x588 */
    const char *texts[8];       /* 0x5A8 the last four are the help lines */
    s32 isCupCleared[4];        /* 0x5C8 */
    s32 isCupOpen[4];           /* 0x5D8 */
    s32 isStageCleared[4][5];   /* 0x5E8 */
} CupView;
typedef struct SaveSlot {
    u8 unk0[0x918];
    s16 cupProgress[4];         /* 0x918 last race that was won in each cup */
} SaveSlot;
/* tables of this file, in their order (the compiler reaches them all from the first) */
s32 sAnmKind[6] = {2, 0, 2, 0, 2, 0};
char sAnmName[6][0x40] = {"m32_01", "m32_01", "m32_02", "m32_02", "m32_03", "m32_03"};
char sModelName[53][0x10] = {"m51", "m51", "m51", "m51", "m52", "m56", "m53", "m56", "m54", "m56", "m55", "m56", "m57", "m58", "m57", "m58", "m57", "m58", "m57", "m58", "m57", "m58", "m57", "m58", "m57", "m58", "m57", "m58", "m57", "m58", "m57", "m58", "m57", "m58", "m57", "m58", "m57", "m58", "m57", "m58", "m57", "m58", "m57", "m58", "m57", "m58", "m57", "m58", "m57", "m58", "m57", "m58", "Btn3A"};
char sNodeName[53][0x10] = {"Model6", "Model7", "Model8", "Model9", "Model10", "Model10", "Model11", "Model11", "Model12", "Model12", "Model13", "Model13", "Model14", "Model14", "Model15", "Model15", "Model16", "Model16", "Model17", "Model17", "Model18", "Model18", "Model19", "Model19", "Model20", "Model20", "Model21", "Model21", "Model22", "Model22", "Model23", "Model23", "Model24", "Model24", "Model25", "Model25", "Model26", "Model26", "Model27", "Model27", "Model28", "Model28", "Model29", "Model29", "Model30", "Model30", "Model31", "Model31", "Model32", "Model32", "Model33", "Model33", "BtnHelp"};
s32 sTextFile[8] = {14, 14, 14, 14, 14, 14, 14, 14};
s32 sTextId[8] = {1262, 1263, 1264, 1265, 1266, 1267, 1268, 1269};
s32 sRaceCount[4] = {4, 5, 5, 4};
s32 sCupFlag[4] = {4096, 8192, 16384, 32768};
extern s32 lbl_802A6AB0[8];     /* text group of each line */
extern void *gTextData;
extern void *gGameData;
extern void *gMenuData;
s32 GameData_CheckFlag880(void *self, s32 flag);
SaveSlot *GameData_GetActiveSlot(void *self);
void GrandprixView_SetButtonState(CupView *self, s32 button, s32 state);
void Anm_SetFrame(Anm *anm, f32 frame);
const char *TextData_GetText(void *self, s32 file, s32 group, s32 id);
void MenuData_SetHelpText(void *self, const char *text);

/* Brings the Grand Prix menu to its starting state: finds out which cups are open, which are won and how far
 * the player got in each, then sets buttons, animations and texts. */
void GrandprixView_Start(CupView *self) {
    void *textData;

    SaveSlot *slot = GameData_GetActiveSlot(gGameData);
    for (s32 i = 0; i < 4; i++) {
        self->isCupCleared[i] = 0;
        self->isCupOpen[i] = 0;
        for (s32 j = 0; j < 5; j++) {
            self->isStageCleared[i][j] = 0;
        }
    }
    /* The first cup is always open. Each of the others opens when the flag of the cup before it is set. */
    self->isCupOpen[0] = 1;
    for (s32 i = 0; i < 3; i++) {
        if (GameData_CheckFlag880(gGameData, sCupFlag[i])) {
            self->isCupOpen[i + 1] = 1;
        }
    }
    for (s32 i = 0; i < 4; i++) {
        if (GameData_CheckFlag880(gGameData, sCupFlag[i])) {
            /* The same flags tell which cups are won. */
            self->isCupCleared[i] = 1;
        }
    }
    for (s32 cup = 0; cup < 4; cup++) {
        if (self->isCupOpen[cup] == 1) {
            /* Mark the races up to the stored progress of the cup. */
            for (s32 j = 0; j < slot->cupProgress[cup] + 1; j++) {
                self->isStageCleared[cup][j] = 1;
            }
        }
    }
    for (s32 i = 0; i < 4; i++) {
        /* All buttons idle, the first one selected. */
        self->buttonState[i] = 1;
        GrandprixView_SetButtonState(self, i, 1);
    }
    self->cursor = 0;
    GrandprixView_SetButtonState(self, 0, 0);
    for (s32 i = 0; i < 24; i++) {
        /* Jump to the last frame, so no change of state is seen when the screen opens. */
        Anm_SetFrame(self->anims[i], self->anims[i]->frameCount);
    }
    textData = gTextData;
    if (textData != NULL) {
        /* Texts 0 to 3 are the names of the cups, 4 to 7 the help lines. */
        for (s32 i = 0; i < 8; i++) {
            self->texts[i] = TextData_GetText(textData, sTextFile[i], lbl_802A6AB0[i], sTextId[i]);
        }
    }
    MenuData_SetHelpText(gMenuData, self->texts[self->cursor + 4]);
    self->visible = 1;
}
}
#pragma cplusplus reset
