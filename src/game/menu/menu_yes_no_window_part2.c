/* game/menu/menu_yes_no_window_part2.c  0x800E7A28-0x800E7C6C. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"


/* 800E7A28 size 0x244 proven: window, two buttons and texts */
typedef struct Mtx34 { f32 m[3][4]; } Mtx34;
void *Mtx34_ctor(Mtx34 *self);
void Mtx34_SetTrans(Mtx34 *self, Vec3f *pos);
void Mtx34_Scale(Mtx34 *self, Vec3f *scale);
void Model_DrawMtx(void *model, void *layer, Mtx34 *mtx, void *option);
void Mtx34_dtor(Mtx34 *self, s32 destroy); /* Mtx34_dtor */
typedef struct YesNoButton {
    /* 0x0 */ void *model;
    /* 0x4 */ Vec3f *pos;
    /* 0x8 */ void **anms;
    /* 0xC */ s32 anmCount;
} YesNoButton;

typedef struct YesNoWindow {
    /* 0x0 */ struct {
        void *model;
        Vec3f *pos;
    } parts[3];
    /* 0x18 */ YesNoButton buttons[2];
    /* 0x38 */ CTextPaneSet *paneSets;
    /* 0x3C */ const char *yesText;
    /* 0x40 */ const char *noText;
    /* 0x44 */ const char *caption;
    /* 0x48 */ const char *line1;
    /* 0x4C */ const char *line2;
    /* 0x50 */ u8 unk50_[0x4];
    /* 0x54 */ const char *okText;
    /* 0x58 */ const char *message;
    /* 0x5C */ u8 unk5C_[0x28];
    /* 0x84 */ CTextPane *captionPane;
    /* 0x88 */ CTextPane *line1Pane;
    /* 0x8C */ CTextPane *line2Pane;
    /* 0x90 */ u8 unk90_[0x8];
    /* 0x98 */ CTextPane *messagePane;
    /* 0x9C */ u8 showPart1;
    /* 0x9D */ u8 showPart2;
    /* 0x9E */ u8 unk9E_[0x3];
    /* 0xA1 */ u8 line1Align;
    /* 0xA2 */ u8 line2Align;
    /* 0xA3 */ u8 unkA3_[0x2];
    /* 0xA5 */ u8 messageAlign;
    /* 0xA6 */ u8 type;  /* 0 yes/no, 1 one button */
    /* 0xA7 */ u8 cursor;
    /* 0xA8 */ u8 unkA8_[0x4];
    /* 0xAC */ Vec3f scale;
    /* 0xB8 */ CButtonGuide *guideYesNo;
    /* 0xBC */ CButtonGuide *guideOk;
} YesNoWindow;

extern const char lbl_80258BE4[]; /* pane names */
extern void *g_sceneManager;
void *SceneManager_GetLayer(void *self, s32 index);
CTextPane *CTextPaneSet_FindPane(CTextPaneSet *self, const char *name);
CTextPane *CTextPaneSet_GetPane(CTextPaneSet *self, s32 index);
f32 CTextPane_DrawText(CTextPane *self, const char *text, s32 wrap, u32 color);
void CButtonGuide_Draw(CButtonGuide *self);

/* Draws the window: background, the plates that are switched on, the buttons, the texts and the button guide.
 * Type 0 has a Yes and a No button, type 1 one OK button. */
void CYesNoWindow_Draw(YesNoWindow *self) {
    void *layer;
    Mtx34 mtx;
    s32 j;
    s32 i;
    Vec3f *pos;

    layer = SceneManager_GetLayer(g_sceneManager, 0x12);
    Mtx34_ctor(&mtx);
    for (i = 0; i < 3; i++) {
        /* parts 1 and 2 are only drawn when they are switched on */
        if (i == 1) {
            if (self->showPart1) {
            } else {
                continue;
            }
        } else if (i == 2) {
            if (!self->showPart2) {
                continue;
            }
        }
        if (self->parts[i].pos != NULL) {
            Mtx34_SetTrans(&mtx, self->parts[i].pos);
            Mtx34_Scale(&mtx, &self->scale);
            Model_DrawMtx(self->parts[i].model, layer, &mtx, NULL);
        }
    }
    /* Yes and No button */
    if (self->type != 1) {
        for (j = 0; j < 2; j++) {
            YesNoButton *button = &self->buttons[j];

            if (button->pos != NULL) {
                Mtx34_SetTrans(&mtx, button->pos);
                Mtx34_Scale(&mtx, &self->scale);
                Model_DrawMtx(button->model, layer, &mtx, NULL);
            }
        }
    } else {

        /* OK: the model of the first button at another place */
        pos = &self->paneSets[6].pos;
        if (pos != NULL) {
            Mtx34_SetTrans(&mtx, pos);
            Mtx34_Scale(&mtx, &self->scale);
            Model_DrawMtx(self->buttons[0].model, layer, &mtx, NULL);
        }
    }
    /* message, two lines and caption */
    CTextPane_DrawText(self->messagePane, self->message, self->messageAlign, -1);
    CTextPane_DrawText(self->line1Pane, self->line1, self->line1Align, -1);
    CTextPane_DrawText(self->line2Pane, self->line2, self->line2Align, -1);
    CTextPane_DrawText(self->captionPane, self->caption, 1, -1);
    /* texts on the buttons and the matching button guide */
    if (self->type == 0) {
        CTextPane_DrawText(CTextPaneSet_FindPane(&self->paneSets[3], lbl_80258BE4 + 0xC), self->yesText, 0, -1);
        CTextPane_DrawText(CTextPaneSet_FindPane(&self->paneSets[4], lbl_80258BE4 + 0x1A), self->noText, 0, -1);
        CButtonGuide_Draw(self->guideYesNo);
    } else {
        CTextPane_DrawText(CTextPaneSet_GetPane(&self->paneSets[6], 0), self->okText, 0, -1);
        CButtonGuide_Draw(self->guideOk);
    }
    Mtx34_dtor(&mtx, -1);
}
