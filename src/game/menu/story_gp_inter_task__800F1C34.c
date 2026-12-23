/* game/menu/story_gp_inter_task__800F1C34.c: CGPInterView_Reset. Belongs to game/menu/story_gp_inter_task.c, kept apart because its declarations differ from its neighbours'. */
/* 800F1C34 size 0x134 proven: cursor 0, anims, six texts (title text is "Intermission") */
#include "wb/menu.h"

#pragma use_lmw_stmw off
typedef struct Anm {
    /* 0x00 */ u8 unk0[0x20];
    /* 0x20 */ s32 length;
} Anm;

void Anm_Restart(Anm *self);
void *Anm_GetObj(Anm *self);
void Anm_SetFrame(Anm *self, f32 frame);
void Anm_dtor(Anm *self, s32 flag);
void Model_SetAnim(void *model, void *anmObj);
void Model_dtor(void *self, s32 flag);
typedef struct CGPInterView {
    /* 0x000 */ CTextPaneSet *paneSets;
    /* 0x004 */ void *models[13];
    /* 0x038 */ void *layoutModels[13];
    /* 0x06C */ Anm *anims[6];
    /* 0x084 */ u8 unk84[0xAC];
    /* 0x130 */ s32 isIdle[3];
    /* 0x13C */ s32 cursor;
    /* 0x140 */ s32 visible;
    /* 0x144 */ u8 unk144[0xC0];
    /* 0x204 */ const char *texts[6];
} CGPInterView;

static char sAnmName[2][0x40] = {"m32_01", "m32_02"};
static char sNewAnmName[1][0x40] = {"C_new01"};
static char sModelName[13][0x10] = {
    "H_m01", "H_m01", "H_m01", "m51", "e_m14", "C_m40", "C_m41", "C_m42", "C_m43", "C_m44", "C_m45", "C_m46", "C_suv01",
};
static char sNodeName[13][0x10] = {
    "Model0", "Model1", "Model2", "Model3", "Model5", "Model4", "Model4", "Model4", "Model4", "Model4", "Model4", "Model4", "BtnHelp",
};
static s32 sTextFile[6] = {19, 19, 19, 19, 19, 19};
static s32 sTextGroup[6] = {0, 0, 1, 0, 0, 1};
static s32 sTextIndex[6] = {1409, 1735, 1301, 1737, 1738, 1739};
extern void *gTextData;
extern void *gMenuData;
const char *TextData_GetText(void *self, s32 file, s32 group, s32 index);
void MenuData_SetHelpText(void *self, const char *text);

/* Puts the Intermission view in its start state: cursor on the first line, all animations at their end, help
 * text for the first line, and the view visible. */
void CGPInterView_Reset(CGPInterView *self) {
    s32 animNo;
    s32 i;
    void *textData;

    /* only the line with the cursor is not idle */
    for (i = 0; i < 3; i++) {
        self->isIdle[i] = 1;
    }
    self->cursor = 0;
    self->isIdle[self->cursor] = 0;
    /* play the "cursor is here" animation on line 0 */
    Anm_Restart(self->anims[0]);
    Model_SetAnim(self->models[0], Anm_GetObj(self->anims[0]));
    for (animNo = 0; animNo < 6; animNo++) {
        /* jump to the last frame, so nothing moves at the start */
        Anm_SetFrame(self->anims[animNo], self->anims[animNo]->length);
    }
    textData = gTextData;
    if (textData != NULL) {
        for (i = 0; i < 6; i++) {
            /* texts 0-2 are the menu lines, 3-5 their help texts */
            self->texts[i] = TextData_GetText(textData, sTextFile[i], sTextGroup[i], sTextIndex[i]);
        }
    }
    MenuData_SetHelpText(gMenuData, self->texts[self->cursor + 3]);
    self->visible = 1;
}
