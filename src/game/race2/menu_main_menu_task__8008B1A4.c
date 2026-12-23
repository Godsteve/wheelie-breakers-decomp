/* game/race2/menu_main_menu_task__8008B1A4.c: MainMenuDisp_Start. Belongs to game/race2/menu_main_menu_task.c, kept apart because its declarations differ from its neighbours'. */
/* 8008B1A4 size 0x15C likely: starts button anims | live: ran only where expected */
#include "wb/race2.h"

#pragma use_lmw_stmw off
/* 0x2B4 bytes seen; six lines of text, five of them have a button */
typedef struct MainMenuDisp {
    void *buttonModel[5]; /* 0x0 */
    void *model14[5]; /* 0x14 */
    Anm *buttonAnm[5 * 6]; /* 0x28 six per button */
    void *modelA0[2]; /* 0xA0 */
    void *modelA8[2]; /* 0xA8 */
    void *cursorModel[6]; /* 0xB0 */
    void *modelC8[6]; /* 0xC8 */
    Anm *anmE0[12]; /* 0xE0 */
    void *res; /* 0x110 */
    Vec3f buttonPos[5]; /* 0x114 */
    Vec3f pos150[2]; /* 0x150 */
    Vec3f cursorPos[6]; /* 0x168 */
    u8 unk1B0[8]; /* 0x1B0 */
    s32 buttonState[5]; /* 0x1B8 */
    s32 cursor; /* 0x1CC */
    s32 visible; /* 0x1D0 */
    Vec3f textPos[6]; /* 0x1D4 */
    Vec3f textSize[6]; /* 0x21C */
    u32 textColor[6]; /* 0x264 */
    s32 textAlign[6]; /* 0x27C 0 left, 2 centre */
    const char *text[6]; /* 0x294 */
    void *buttonGuide; /* 0x2AC */
    f32 scaleX; /* 0x2B0 */
} MainMenuDisp;
extern GameData *gGameData;
extern TextData *gTextData;
extern s32 lbl_80268AF0[]; /* text group per line */
extern s32 lbl_802A6920[]; /* sub group per line */
extern s32 lbl_80268B08[]; /* text id per line */
void MainMenuDisp_SetButtonState(MainMenuDisp *self, s32 button, s32 state);
void Anm_SetFrame(Anm *anm, f32 frame);
void Anm_Stop(Anm *anm);
const char *TextData_GetText(TextData *self, s32 group, s32 sub, s32 id);

/* Puts the main menu into its start state: the button chosen last time is selected again, all animations stand
 * still, and the texts are fetched. */
void MainMenuDisp_Start(MainMenuDisp *self) {
    TextData *textData;
    s32 i;
    s32 j;
    s32 k;
    s32 l;

    for (i = 0; i < 5; i++) {
        self->buttonState[i] = 1;
        MainMenuDisp_SetButtonState(self, i, 1);
    }
    /* The last position is kept in the game data. */
    self->cursor = gGameData->menuCursor[2];
    MainMenuDisp_SetButtonState(self, self->cursor, 0);
    /* Button animations stand at their end, so the menu does not move at the start. */
    for (j = 0; j < 30; j++) {
        Anm_SetFrame(self->buttonAnm[j], self->buttonAnm[j]->maxFrame);
    }
    for (k = 0; k < 12; k++) {
        Anm_SetFrame(self->anmE0[k], 0.0f);
        Anm_Stop(self->anmE0[k]);
    }
    textData = gTextData;
    if (textData != NULL) {
        /* Texts of the menu; three tables give the text group and number. */
        for (l = 0; l < 6; l++) {
            self->text[l] = TextData_GetText(textData, lbl_80268AF0[l], lbl_802A6920[l], lbl_80268B08[l]);
        }
    }
    self->visible = 1;
}
