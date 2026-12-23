/* game/race1/system_font_mgr_part3.c  0x80074978-0x80074984. File name and borders are suggestions; see docs/regions/race1.md. */
#include "wb/race1.h"

f32 FontMgr_AddText(void *self, s32 wrap, u32 color, f32 x, f32 y, f32 z, f32 width, s32 fontKind, const char *text);
f32 FontMgr_Print(void *self, s32 wrap, u32 color, f32 x, f32 y, f32 width, s32 fontKind, const char *text);

/* 80074978 size 0xC tested: FontMgr_AddText with depth -0.39 | live: main menu, off: only the scrolling text that has a fixed left start (help line) disappears */
/* returns the x where the text ends */
f32 FontMgr_Print(void *self, s32 wrap, u32 color, f32 x, f32 y, f32 width, s32 fontKind, const char *text) {
    return FontMgr_AddText(self, wrap, color, x, y, -0.39f, width, fontKind, text);
}
