/* game/menu/menu_yes_no_window__800E808C.c: CYesNoWindow_SetCaption. Belongs to game/menu/menu_yes_no_window.c, kept apart because its declarations differ from its neighbours'. */
/* 800E808C size 0x6C tested: text +44, pane font_18_C_b | live: puts the given text in small letters over the buttons */
#include "wb/menu.h"

typedef struct YesNoWindow {
    /* 0x0 */ u8 unk0_[0x38];
    /* 0x38 */ CTextPaneSet *paneSets;
    /* 0x3C */ u8 unk3C_[0x8];
    /* 0x44 */ const char *caption;
    /* 0x48 */ u8 unk48_[0x1C];
    /* 0x64 */ const char *defaultCaption;
    /* 0x68 */ u8 unk68_[0x1C];
    /* 0x84 */ CTextPane *captionPane;
    /* 0x88 */ u8 unk88_[0x18];
    /* 0xA0 */ s8 captionAlign;
} YesNoWindow;

extern const char lbl_80258BE4[]; /* pane names; +0x42 is "font_24_C_a" */
CTextPane *CTextPaneSet_FindPane(CTextPaneSet *self, const char *name);

/* Sets the caption of the window. NULL as text takes the standard caption, NULL as pane takes the place from
 * the layout. The last parameter is stored as captionAlign, but CYesNoWindow_Draw always passes 1 for it (the
 * wrap argument of CTextPane_DrawText). */
void CYesNoWindow_SetCaption(YesNoWindow *self, const char *text, CTextPane *pane, s8 align) {
    self->captionAlign = align;
    if (text != NULL) {
        self->caption = text;
    } else {
        self->caption = self->defaultCaption;
    }
    if (pane != NULL) {
        self->captionPane = pane;
    } else {
        self->captionPane = CTextPaneSet_FindPane(self->paneSets, lbl_80258BE4 + 0x42);
    }
}
