/* game/menu/matchup_match_up_top_task__8011C5E4.c: CMatchUpTopView_Reset. Belongs to game/menu/matchup_match_up_top_task.c, kept apart because its declarations differ from its neighbours'. */
/* 8011C5E4 size 0x14C proven: texts VS COM, 2, 3, 4 Player Race; cursor gGame->353c */
#include "wb/menu.h"

#pragma cplusplus on
extern "C" {
typedef struct Anm {
    u8 unk0[0x20];
    s32 length;
} Anm;

typedef struct CMatchUpTopView {
    void *models[14];
    Anm *anims[31];             /* 0x38: six per item */
    Vec3f modelPos[7];          /* 0xB4 */
    u8 unk108[8];
    s32 itemState[5];           /* 0x110 */
    s32 cursor;
    s32 visible;
    Vec3f textPos[12];          /* 0x12C */
    Vec3f textSize[12];         /* 0x1BC */
    s32 fontSize[12];           /* 0x24C */
    s32 textAlign[12];          /* 0x27C: 0 left, 2 centre */
    const char *texts[12];      /* 0x2AC: helps start at 6 */
    CButtonGuide *guide;
    f32 widthScale;             /* 0.75 in widescreen */
} CMatchUpTopView;
extern void *gTextData;
extern void *gMenuData;
const char *TextData_GetText(void *textData, s32 file, s32 group, s32 name);
void MenuData_SetHelpText(void *menuData, const char *text);
void Anm_SetFrame(Anm *anm, f32 frame);
void Anm_Restart(Anm *anm);
void *Anm_GetObj(Anm *anm);
void Model_SetAnim(void *model, void *obj);
extern s32 sMatchUpTopTextGroup[12];
extern s32 lbl_802A7D80[12];
extern s32 sMatchUpTopTextId[12];
extern u8 *gGameData;
void CMatchUpTopView_SetItemState(CMatchUpTopView *self, s32 item, s32 state);

/* Puts the match-up top menu in its start state: the cursor on the number of players chosen last time, all
 * animations at their last frame, and the texts. */
void CMatchUpTopView_Reset(CMatchUpTopView *self) {
    void *textData;

    for (s32 i = 0; i < 5; i++) {
        /* state 1: normal */
        self->itemState[i] = 1;
        CMatchUpTopView_SetItemState(self, i, 1);
    }
    self->cursor = *(s32 *)(gGameData + 0x353C);
    /* state 0: under the cursor */
    CMatchUpTopView_SetItemState(self, self->cursor, 0);
    for (s32 i = 0; i < 30; i++) {
        Anm_SetFrame(self->anims[i], (f32)self->anims[i]->length);
    }
    textData = gTextData;
    /* texts 1 to 4 are the items; the help line of item n is text n + 6 */
    if (textData != NULL) {
        for (s32 text = 0; text < 12; text++) {
            self->texts[text] = TextData_GetText(textData, sMatchUpTopTextGroup[text], lbl_802A7D80[text], sMatchUpTopTextId[text]);
        }
    }
    MenuData_SetHelpText(gMenuData, self->texts[self->cursor + 6]);
    self->visible = 1;
}
}
#pragma cplusplus reset
