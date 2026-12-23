/* game/menu/menu_keyboard_window__800EEBD8.c: CKeyboardWindow_Reset. Belongs to game/menu/menu_keyboard_window.c, kept apart because its declarations differ from its neighbours'. */
/* 800EEBD8 size 0x1C0 proven: clears text buffer +14d4, cursor */
#include "wb/menu.h"

#pragma use_lmw_stmw off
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
void Model_SetAnim(void *model, void *anim);
void *Anm_GetObj(void *self);
void Anm_Restart(void *self);
void *memcpy(void *dst, const void *src, u32 size);
void *memset(void *dst, s32 value, u32 size);
char *strcat(char *dst, const char *src);
const char *TextData_GetText(void *self, s32 file, s32 group, s32 index);
void MenuData_SetHelpText(void *self, const char *text);
extern void *gTextData;
extern void *gMenuData;
extern const char sKeyboardCursorMark[2]; /* cursor mark */

/* three texts; the loop that reads them runs over all keys (error of the game) */
extern s32 sKeyTextFile[]; /* text file: 19, 12, 12 */
extern s32 sKeyTextGroup[]; /* text group: 0, 0, 0 */
extern s32 sKeyTextIndex[]; /* text number: 1206, 1207, 1210 */

#pragma dont_inline off
#pragma inline_depth(8)
#pragma always_inline on
/* state 0: chosen, 1: not chosen */
static inline void CKeyboardWindow_SetKeyState(KeyboardWindow *self, s32 key, s32 state) {
    s32 anim;

    self->keyState[key] = state;
    anim = key * 2 + state;
    Anm_Restart(self->keyAnims[anim]);
    Model_SetAnim(self->keyModels[key], Anm_GetObj(self->keyAnims[anim]));
}

/* Puts the keyboard window in its start state: empty text, cursor on the first key, no dialog open, and the
 * texts for the question and the message fetched. */
void CKeyboardWindow_Reset(KeyboardWindow *self) {
    void *textData;
    s32 i1;
    s32 i2;
    s32 i3;

    /* the letters sit a little higher on the keys with the Japanese font */
    if (self->latinOnly == 0) {
        self->textOffsetY = 6.0f;
    } else {
        self->textOffsetY = 0.0f;
    }
    self->confirmOpen = 0;
    self->messageOpen = 0;
    self->messageVisible = 1;
    self->unk15B4 = 0;
    /* text is the real input; shownText is the same with a cursor mark at the end */
    memset(self->text, 0, 0x1F);
    memcpy(self->shownText, self->text, 0x1F);
    strcat(self->shownText, sKeyboardCursorMark);
    self->textLength = 0;
    for (i1 = 0; i1 < 73; i1++) {
        /* 1 = not chosen, 0 = chosen */
        CKeyboardWindow_SetKeyState(self, i1, 1);
    }
    self->cursor = 0;
    CKeyboardWindow_SetKeyState(self, self->cursor, 0);
    textData = gTextData;
    if (textData != NULL) {
        /* only the first three entries are real texts (1 = question, 2 = message); the loop reads on behind the tables */
        for (i2 = 0; i2 < 74; i2++) {
            self->texts[i2] = TextData_GetText(textData, sKeyTextFile[i2], sKeyTextGroup[i2], sKeyTextIndex[i2]);
        }
    }
    for (i3 = 0; i3 < 16; i3++) {
        /* number of bytes of each typed letter (1 or 2) */
        self->charWidth[i3] = 0;
    }
    MenuData_SetHelpText(gMenuData, NULL);
    self->state = 1;
    self->unk1558 = 1;
}
#pragma use_lmw_stmw on
