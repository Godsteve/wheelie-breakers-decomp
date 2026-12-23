/* game/story/menu_profiledataview__800A83CC.c: ProfileDataView_Draw. Belongs to game/story/menu_profiledataview.c, kept apart because its declarations differ from its neighbours'. */
/* 800A83CC size 0x3B8 tested: draws the models, then texts, button guide; class name invented | live: off: list and data box vanish */
#include "wb/story.h"

extern void *gGameData;
extern void *gFontMgr;

typedef struct ProfileDataView {
    void *models[14]; /* 0x000 */
    u8 unk38[0x7C];
    StoryVec3 modelPos[7]; /* 0x0B4 */
    u8 unk108[0x1C];
    s32 cursor; /* 0x124 */
    u8 unk128[0x4];
    s32 ready; /* 0x12C */
    s32 dialog; /* 0x130: 1 yes/no, 2 message */
    StoryVec3 textPos[12]; /* 0x134: 0-4 slot names, 5-11 details */
    StoryVec3 textSize[12]; /* 0x1C4 */
    s32 fontSize[12]; /* 0x254 */
    s32 textAlign[12]; /* 0x284: 0 left, 1 right, 2 centre */
    void *texts[4]; /* 0x2B4: 0 empty slot, 1-3 labels */
    u8 unk2C4[0x18];
    void *yesNoDialog; /* 0x2DC */
    void *okDialog; /* 0x2E0 */
    u8 unk2E4[0x84];
    void *buttonGuide; /* 0x368 */
    f32 wideScale; /* 0x36C */
} ProfileDataView;

extern s32 lbl_8026A558[7]; /* place of each detail line */
extern char lbl_80255AC8[]; /* strings: +0x10 "%d", +0x13 "%02d:%02d:%02d" */

#pragma cplusplus on
extern "C" {
void Mtx34_ctor(void *mtx);
void Mtx34_SetTrans(void *mtx, StoryVec3 *trans);
void Mtx34_Scale(void *mtx, StoryVec3 *scale);
void Mtx34_dtor(void *mtx, s32 flag);
void Model_DrawMtx(void *model, void *layer, void *mtx, void *scaleVec);
f32 FontMgr_Print(void *self, s32 wrap, f32 x, f32 y, f32 width, u32 color, s32 fontKind, const char *text);
f32 FontMgr_PrintAligned(void *self, s32 wrap, f32 left, f32 y, f32 right, f32 width, u32 color, s32 fontKind, const char *text);
void FontMgr_PrintRight(void *self, s32 wrap, f32 x, f32 y, f32 width, u32 color, s32 fontKind, const char *text);
void CButtonGuide_Draw(void *guide);
char *strcpy(char *dst, const char *src);
s32 sprintf(char *dst, const char *format, ...);
char *GameData_GetSlotName(void *self, s32 slot);
s32 GameData_IsSlotUsed(void *self, s32 slot);
u32 GameData_GetSlotCardKindCount(void *self, s32 slot);
u32 GameData_GetSlotBikeCount(void *self, s32 slot);
u32 GameData_GetSlotPlayTime(void *self, s32 slot);
void MenuDialogYesNo_Draw(void *self, void *layer, s32 visible);
void MenuDialogOk_Draw(void *self, void *layer, s32 showButton);

/* Draws the profile list page: 5 save slots with their names, the details of the selected slot, and an open
 * dialog on top. */
void ProfileDataView_Draw(ProfileDataView *self, void *layer) {
    if (self->ready) {
        for (s32 i = 0; i < 7; i++) {
            f32 mtx[3][4];
            StoryVec3 scale;

            Mtx34_ctor(mtx);
            Mtx34_SetTrans(mtx, &self->modelPos[i]);
            scale.x = self->wideScale;
            scale.y = 1.0f;
            scale.z = 1.0f;
            Mtx34_Scale(mtx, &scale);
            if (i != 6) {
                Model_DrawMtx(self->models[i], layer, mtx, NULL);
            }
            if (i < 5) {
                char name[64];

                strcpy(name, GameData_GetSlotName(gGameData, i));
                /* An empty slot shows a fixed text instead of a name. */
                if (!GameData_IsSlotUsed(gGameData, i)) {
                    strcpy(name, (char *)self->texts[0]);
                }
                f32 left = self->textPos[i].x - self->textSize[i].x / 2.0f;
                FontMgr_PrintAligned(gFontMgr, 0, left, self->textPos[i].z, left + self->textSize[i].x, self->textSize[i].x, -1,
                                     self->fontSize[i], name);
            }
            Mtx34_dtor(mtx, -1);
        }
    }
    for (s32 i = 0; i < 7; i++) {
        /* Details: line 6 is the name, even lines are labels, odd lines values. */
        if (GameData_IsSlotUsed(gGameData, self->cursor)) {
            char text[64];
            s32 color = -1;

            if (i == 6) {
                strcpy(text, GameData_GetSlotName(gGameData, self->cursor));
            } else if (i % 2 == 0) {
                strcpy(text, (char *)self->texts[i / 2 + 1]);
            } else {
                /* Number of different cards. 126 is all of them and is shown in yellow. */
                if (i == 1) {
                    sprintf(text, lbl_80255AC8 + 0x10, GameData_GetSlotCardKindCount(gGameData, self->cursor));
                    if (GameData_GetSlotCardKindCount(gGameData, self->cursor) >= 126) {
                        color = 0xFFFF7FFF;
                    }
                }
                /* Number of Duel Runners. 16 is all of them and is shown in yellow. */
                if (i == 3) {
                    sprintf(text, lbl_80255AC8 + 0x10, GameData_GetSlotBikeCount(gGameData, self->cursor));
                    if (GameData_GetSlotBikeCount(gGameData, self->cursor) >= 16) {
                        color = 0xFFFF7FFF;
                    }
                }
                /* Play time as hours, minutes and seconds. */
                if (i == 5) {
                    u32 seconds = GameData_GetSlotPlayTime(gGameData, self->cursor);
                    u32 minutes = seconds / 60;
                    u32 hours = minutes / 60;

                    sprintf(text, lbl_80255AC8 + 0x13, hours, minutes % 60, seconds % 60);
                }
            }
            /* Print it with the alignment of its field: 2 centred, 1 right, otherwise left. */
            if (self->textAlign[lbl_8026A558[i] + 5] == 2) {
                f32 left = self->textPos[lbl_8026A558[i] + 5].x - self->textSize[lbl_8026A558[i] + 5].x / 2.0f;

                FontMgr_PrintAligned(gFontMgr, 0, left, self->textPos[lbl_8026A558[i] + 5].z,
                                     left + self->textSize[lbl_8026A558[i] + 5].x, self->textSize[lbl_8026A558[i] + 5].x, color,
                                     self->fontSize[lbl_8026A558[i] + 5], text);
            } else if (self->textAlign[lbl_8026A558[i] + 5] == 1) {
                FontMgr_PrintRight(gFontMgr, 0, self->textPos[lbl_8026A558[i] + 5].x, self->textPos[lbl_8026A558[i] + 5].z,
                                   self->textSize[lbl_8026A558[i] + 5].x, color, self->fontSize[i + 5], text);
            } else {
                FontMgr_Print(gFontMgr, 0, self->textPos[lbl_8026A558[i] + 5].x, self->textPos[lbl_8026A558[i] + 5].z,
                              self->textSize[lbl_8026A558[i] + 5].x, color, self->fontSize[i + 5], text);
            }
        }
    }
    /* Open dialog, on top of everything else. */
    if (self->dialog == 1) {
        MenuDialogYesNo_Draw(self->yesNoDialog, layer, 1);
    } else if (self->dialog == 2) {
        MenuDialogOk_Draw(self->okDialog, layer, 1);
    }
    CButtonGuide_Draw(self->buttonGuide);
}
}
#pragma cplusplus reset
