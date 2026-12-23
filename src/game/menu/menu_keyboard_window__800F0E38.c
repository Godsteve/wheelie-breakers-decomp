/* game/menu/menu_keyboard_window__800F0E38.c: CKeyboardWindow_SetText. Belongs to game/menu/menu_keyboard_window.c, kept apart because its declarations differ from its neighbours'. */
/* 800F0E38 size 0x10C proven: copies string with SJIS lead byte widths */
#include "wb/menu.h"

extern const char sKeyboardCursorMark[2]; /* cursor mark */
void *memcpy(void *dst, const void *src, u32 size);
void *memset(void *dst, s32 value, u32 size);
char *strcat(char *dst, const char *src);

typedef struct KeyboardWindow {
    /* 0x0 */ u8 unk0_[0x14D4];
    /* 0x14D4 */ char text[0x1F];
    /* 0x14F3 */ char shownText[0x61];  /* text with the cursor mark */
    /* 0x1554 */ s32 textLength;
    /* 0x1558 */ u8 unk1558_[0x4];
    /* 0x155C */ s32 charWidth[16];  /* 1 or 2 bytes per letter */
    /* 0x159C */ s32 maxLength;
} KeyboardWindow;

/* Fills a text into the keyboard window, for example the old name. The text is in Shift-JIS, where a letter has
 * one or two bytes; the width of each letter is stored so that it can be deleted later. */
void CKeyboardWindow_SetText(KeyboardWindow *self, const u8 *text) {
    s32 size = 0;
    s32 i;

    for (i = 0; i < 26; i++) {
        /* first byte of a letter with two bytes */
        if ((text[i] >= 0x81 && text[i] <= 0x9F) || (text[i] >= 0xE0 && text[i] <= 0xEF)) {
            size += 2;
            i++;
            self->charWidth[self->textLength] = 2;
            self->textLength++;
        } else if (text[i] != 0) {
            size += 1;
            self->charWidth[self->textLength] = 1;
            self->textLength++;
        } else {
            break;
        }
    }
    /* shownText is the text with a cursor mark, if there is still room */
    memcpy(self->text, text, size);
    memset(self->shownText, 0, 0x20);
    memcpy(self->shownText, self->text, 0x1F);
    if (self->textLength < self->maxLength) {
        strcat(self->shownText, sKeyboardCursorMark);
    }
}
