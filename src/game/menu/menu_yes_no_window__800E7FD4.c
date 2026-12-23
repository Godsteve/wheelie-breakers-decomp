/* game/menu/menu_yes_no_window__800E7FD4.c: CYesNoWindow_SetLine2. Belongs to game/menu/menu_yes_no_window.c, kept apart because its declarations differ from its neighbours'. */
/* 800E7FD4 size 0x60 tested: text +4c, default pane font_18_C_a_3 | live: puts the given text on the second line */
#include "wb/menu.h"

typedef struct YesNoWindow {
    /* 0x0 */ u8 unk0_[0x38];
    /* 0x38 */ CTextPaneSet *paneSets;
    /* 0x3C */ u8 unk3C_[0xC];
    /* 0x48 */ const char *line1;
    /* 0x4C */ const char *line2;
    /* 0x50 */ u8 unk50_[0x38];
    /* 0x88 */ CTextPane *line1Pane;
    /* 0x8C */ CTextPane *line2Pane;
    /* 0x90 */ u8 unk90_[0xC];
    /* 0x9C */ s8 line1Color;
    /* 0x9D */ s8 line2Color;
    /* 0x9E */ u8 unk9E_[0x3];
    /* 0xA1 */ s8 line1Align;
    /* 0xA2 */ s8 line2Align;
} YesNoWindow;

extern const char lbl_80258BE4[]; /* pane names; +0x28 is "font_18_C_a_3" */
CTextPane *CTextPaneSet_FindPane(CTextPaneSet *self, const char *name);

/* Sets the second text line of the window. pane is the place of the text; NULL takes the place from the layout.
 * The colour is stored, but CYesNoWindow_Draw does not use it. */
void CYesNoWindow_SetLine2(YesNoWindow *self, const char *text, s8 color, CTextPane *pane, s8 align) {
    self->line2 = text;
    self->line2Align = align;
    self->line2Color = color;
    if (pane != NULL) {
        self->line2Pane = pane;
    } else {
        self->line2Pane = CTextPaneSet_FindPane(&self->paneSets[2], lbl_80258BE4 + 0x28);
    }
}
