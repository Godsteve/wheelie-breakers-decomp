/* game/race1/system_font_mgr__80074A4C.c: FontMgr_PrintRightZ. Belongs to game/race1/system_font_mgr.c, kept apart because its declarations differ from its neighbours'. */
/* 80074A4C size 0xC0 likely: same with a given depth | live: ran only where expected */
#include "wb/race1.h"

typedef struct FontChar {
    /* 0x00 */ f32 x;
    u8 unk4[0x218];
} FontChar; /* size 0x21C */
typedef struct FontMgrChars {
    /* 0x00000 */ s32 charCount;
    /* 0x00004 */ s32 topCharCount;
    /* 0x00008 */ FontChar chars[256];
    /* 0x21C08 */ FontChar topChars[1];
} FontMgrChars;
f32 FontMgr_AddText(FontMgrChars *self, s32 wrap, u32 color, f32 x, f32 y, f32 z, f32 width, s32 fontKind, const char *text);

/* Prints a text with its right end at x and with its own depth z. The text is added as normal text first; then
 * its pieces are moved left by the width of its last line. */
void FontMgr_PrintRightZ(FontMgrChars *self, s32 wrap, u32 color, f32 x, f32 y, f32 z, f32 width, s32 fontKind, const char *text) {
    s32 charNo = self->charCount;
    s32 topCharNo = self->topCharCount;
    /* FontMgr_AddText returns the x where the text ends. */
    f32 textWidth = FontMgr_AddText(self, wrap, color, x, y, z, width, fontKind, text) - x;

    /* Move all new entries, in the list of text pieces and in the list of ruby pieces. */
    for (; charNo < self->charCount + 1; charNo++) {
        self->chars[charNo].x -= textWidth;
    }
    for (; topCharNo < self->topCharCount + 1; topCharNo++) {
        self->topChars[topCharNo].x -= textWidth;
    }
}
