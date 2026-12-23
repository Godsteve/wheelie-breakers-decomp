/* game/menu/menu_yes_no_window__800E8034.c: CYesNoWindow_SetMessage. Belongs to game/menu/menu_yes_no_window.c, kept apart because its declarations differ from its neighbours'. */
/* 800E8034 size 0x58 tested: text +58, pane font_24_C_a | live: puts the given text in large letters in the middle of the window (card name in the Destiny Draw question) */
#include "wb/menu.h"

typedef struct YesNoWindow {
    /* 0x0 */ u8 unk0_[0x38];
    /* 0x38 */ CTextPaneSet *paneSets;
    /* 0x3C */ u8 unk3C_[0x1C];
    /* 0x58 */ const char *message;
    /* 0x5C */ u8 unk5C_[0x3C];
    /* 0x98 */ CTextPane *messagePane;
    /* 0x9C */ u8 unk9C_[0x9];
    /* 0xA5 */ s8 messageAlign;
} YesNoWindow;

extern const char lbl_80258BE4[]; /* pane names; +0x36 is "font_18_C_a_3" part */
CTextPane *CTextPaneSet_FindPane(CTextPaneSet *self, const char *name);

/* Sets the message of the window. pane is the place of the text; NULL takes the place from the layout. */
void CYesNoWindow_SetMessage(YesNoWindow *self, const char *text, CTextPane *pane, s8 align) {
    self->message = text;
    self->messageAlign = align;
    if (pane != NULL) {
        self->messagePane = pane;
    } else {
        self->messagePane = CTextPaneSet_FindPane(self->paneSets, lbl_80258BE4 + 0x36);
    }
}
