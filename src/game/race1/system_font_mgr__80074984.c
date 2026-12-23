/* game/race1/system_font_mgr__80074984.c: FontMgr_PrintRight. Belongs to game/race1/system_font_mgr.c, kept apart because its declarations differ from its neighbours'. */
/* 80074984 size 0xC8 tested: moves new lines left by the text width, depth -0.39 | live: profile screen, off: only the three right-aligned numbers disappear */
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

/* Prints a text with its right end at x. The text is added as normal text first; then its pieces are moved
 * left by the width of its last line. */
void FontMgr_PrintRight(FontMgrChars *self, s32 wrap, u32 color, f32 x, f32 y, f32 width, s32 fontKind, const char *text) {
    s32 topCharNo;
    s32 charNo;
    f32 textWidth;

    charNo = self->charCount;
    topCharNo = self->topCharCount;
    /* FontMgr_AddText returns the x where the text ends; -0.39 is the usual depth. */
    textWidth = FontMgr_AddText(self, wrap, color, x, y, -0.39f, width, fontKind, text) - x;
    /* Move all new entries, in the list of text pieces and in the list of ruby pieces. */
    for (; charNo < self->charCount + 1; charNo++) {
        self->chars[charNo].x -= textWidth;
    }
    for (; topCharNo < self->topCharCount + 1; topCharNo++) {
        self->topChars[topCharNo].x -= textWidth;
    }
}
