/* game/menu/menu_keyboard_window__800EEE50.c: CKeyboardWindow_Draw. Belongs to game/menu/menu_keyboard_window.c, kept apart because its declarations differ from its neighbours'. */
/* 800EEE50 size 0x42C proven: draws 75 keys, text, dialogs */
#include "wb/menu.h"

#pragma use_lmw_stmw off
typedef struct Mtx34 {
    f32 m[3][4];
} Mtx34;

typedef struct GraphicsSystem {
    /* 0x00 */ u8 unk0[0x18];
    /* 0x18 */ u8 widescreen;
} GraphicsSystem;

extern GraphicsSystem *g_graphics;
extern void *g_sceneManager;

void *memcpy(void *dst, const void *src, u32 size);
void *SceneManager_GetLayer(void *sceneManager, s32 layer);
void Mtx34_ctor(Mtx34 *mtx);
void Mtx34_dtor(Mtx34 *mtx, s32 flag);
void Mtx34_SetTrans(Mtx34 *mtx, Vec3f *trans);
void Mtx34_Scale(Mtx34 *mtx, Vec3f *scale);
void Model_DrawMtx(void *model, void *layer, Mtx34 *mtx, void *color);
typedef struct KeyboardWindow {
    /* 0x0000 */ void *keyModels[75];
    /* 0x012C */ void *textModels[75];
    /* 0x0258 */ void *keyAnims[146];  /* two for each key: chosen, not chosen */
    /* 0x04A0 */ void *res;
    /* 0x04A4 */ void *confirmDialog;
    /* 0x04A8 */ void *messageDialog;
    /* 0x04AC */ Vec3f keyPos[75];  /* 74: the button guide */
    /* 0x0830 */ u8 unk830[8];
    /* 0x0838 */ s32 keyState[73];  /* 0: chosen, 1: not chosen */
    /* 0x095C */ s32 cursor;
    /* 0x0960 */ s32 state;
    /* 0x0964 */ s32 page;  /* which set of letters */
    /* 0x0968 */ Vec3f textPos[74];  /* 73: the text line */
    /* 0x0CE0 */ Vec3f textSize[74];
    /* 0x1058 */ s32 fontSize[74];
    /* 0x1180 */ s32 textAlign[74];
    /* 0x12A8 */ const char *texts[74];
    /* 0x13D0 */ u8 unk13D0[0x100];
    /* 0x14D0 */ s32 messageVisible;
    /* 0x14D4 */ char text[0x1F];
    /* 0x14F3 */ char shownText[0x61];  /* text with the cursor mark */
    /* 0x1554 */ s32 textLength;
    /* 0x1558 */ u8 unk1558;
    /* 0x1559 */ u8 confirmOpen;
    /* 0x155A */ u8 messageOpen;
    /* 0x155C */ s32 charWidth[16];  /* 1 or 2 bytes per letter */
    /* 0x159C */ s32 maxLength;
    /* 0x15A0 */ u8 latinOnly;  /* no keys 3 and 4 (kana), own set of signs */
    /* 0x15A4 */ CButtonGuide *buttonGuide;
    /* 0x15A8 */ f32 scaleX;
    /* 0x15AC */ f32 textOffsetY;
    /* 0x15B0 */ u8 unk15B0;
    /* 0x15B4 */ s32 unk15B4;
} KeyboardWindow;
f32 FontMgr_Print(void *self, s32 wrap, u32 color, f32 x, f32 y, f32 width, s32 fontKind, const char *text);
f32 FontMgr_PrintAligned(void *self, s32 wrap, u32 color, f32 left, f32 y, f32 right, f32 width, s32 fontKind, const char *text);
void MenuDialogOk_Draw(void *self, void *layer, s32 showButton);
void MenuDialogYesNo_Draw(void *self, void *layer, s32 visible);
void CButtonGuide_Draw(CButtonGuide *self);
extern void *gFontMgr;

/* texts of the keys, 75 for each set of letters */
static char sEarlierNames[0x9F8] = {"m32_01"};
static char sHiragana[3][75][0x10] = {"OK"};
static char sKatakana[3][75][0x10] = {"OK"};
static char sEarlierNames2[0x388] = {"H_m09"};
static char sLatin[75][0x10] = {"OK"};
static char sSigns[75][0x10] = {"OK"};
static char sLatinSigns[75][0x10] = {"OK"};

/* Draws the keyboard window: the keys, the letters of the open page, the typed text, an open dialog and the
 * button guide. The parameter visible is not used. */
void CKeyboardWindow_Draw(KeyboardWindow *self, void *layer, s32 visible) {
    s32 i1;
    s32 i2;

    if (self->state != 0) {
        /* keys; 3 and 4 (they open the Hiragana and Katakana page) are left out when only Latin letters are allowed */
        for (i1 = 0; i1 < 75; i1++) {
            if (self->latinOnly && (i1 == 3 || i1 == 4)) {
                continue;
            }
            {
                Mtx34 mtx;
                Vec3f scale;

                Mtx34_ctor(&mtx);
                Mtx34_SetTrans(&mtx, &self->keyPos[i1]);
                scale.x = self->scaleX;
                scale.y = 1.0f;
                scale.z = 1.0f;
                Mtx34_Scale(&mtx, &scale);
                /* place 74 has no key */
                if (i1 != 74) {
                    Model_DrawMtx(self->keyModels[i1], layer, &mtx, NULL);
                }
                Mtx34_dtor(&mtx, -1);
            }
        }
    }
    /* letters on the keys */
    for (i2 = 0; i2 < 73; i2++) {
        if (self->latinOnly && (i2 == 3 || i2 == 4)) {
            continue;
        }
        /* left aligned letters; the page chooses the table */
        if (self->textAlign[i2] == 0) {
            switch (self->page) {
                case 0:
                    FontMgr_Print(gFontMgr, 1, -1, self->textPos[i2].x, self->textPos[i2].z - self->textOffsetY,
                                  self->textSize[i2].x, self->fontSize[i2], sHiragana[0][i2]);
                    break;
                case 1:
                    FontMgr_Print(gFontMgr, 1, -1, self->textPos[i2].x, self->textPos[i2].z - self->textOffsetY,
                                  self->textSize[i2].x, self->fontSize[i2], sKatakana[0][i2]);
                    break;
                case 2:
                    FontMgr_Print(gFontMgr, 1, -1, self->textPos[i2].x, self->textPos[i2].z - self->textOffsetY,
                                  self->textSize[i2].x, self->fontSize[i2], sLatin[i2]);
                    break;
                case 3:
                    if (self->latinOnly) {
                        FontMgr_Print(gFontMgr, 1, -1, self->textPos[i2].x, self->textPos[i2].z - self->textOffsetY,
                                      self->textSize[i2].x, self->fontSize[i2], sLatinSigns[i2]);
                    } else {
                        FontMgr_Print(gFontMgr, 1, -1, self->textPos[i2].x, self->textPos[i2].z - self->textOffsetY,
                                      self->textSize[i2].x, self->fontSize[i2], sSigns[i2]);
                    }
                    break;
            }
        /* centred letters, with the same tables */
        } else if (self->textAlign[i2] == 2) {
            f32 width = self->textSize[i2].x;
            f32 left = self->textPos[i2].x - width / 2.0f;

            switch (self->page) {
                case 0:
                    FontMgr_PrintAligned(gFontMgr, 0, -1, left, self->textPos[i2].z - self->textOffsetY,
                                         left + width, width, self->fontSize[i2], sHiragana[0][i2]);
                    break;
                case 1:
                    FontMgr_PrintAligned(gFontMgr, 0, -1, left, self->textPos[i2].z - self->textOffsetY,
                                         left + width, width, self->fontSize[i2], sKatakana[0][i2]);
                    break;
                case 2:
                    FontMgr_PrintAligned(gFontMgr, 0, -1, left, self->textPos[i2].z - self->textOffsetY,
                                         left + width, width, self->fontSize[i2], sLatin[i2]);
                    break;
                case 3:
                    if (self->latinOnly) {
                        FontMgr_PrintAligned(gFontMgr, 0, -1, left, self->textPos[i2].z - self->textOffsetY,
                                             left + width, width, self->fontSize[i2], sLatinSigns[i2]);
                    } else {
                        FontMgr_PrintAligned(gFontMgr, 0, -1, left, self->textPos[i2].z - self->textOffsetY,
                                             left + width, width, self->fontSize[i2], sSigns[i2]);
                    }
                    break;
            }
        }
    }
    {
        /* typed text with the cursor mark */
        f32 width = self->textSize[73].x;
        f32 left = self->textPos[73].x - width / 2.0f;

        FontMgr_PrintAligned(gFontMgr, 0, -1, left, self->textPos[73].z - self->textOffsetY, left + width, width,
                             self->fontSize[73], self->shownText);
    }
    /* while the message is open the question is not drawn */
    if (self->messageOpen) {
        if (self->messageVisible) {
            MenuDialogOk_Draw(self->messageDialog, layer, self->confirmOpen);
        }
    } else if (self->confirmOpen) {
        MenuDialogYesNo_Draw(self->confirmDialog, layer, self->confirmOpen);
    }
    CButtonGuide_Draw(self->buttonGuide);
}
#pragma use_lmw_stmw on
