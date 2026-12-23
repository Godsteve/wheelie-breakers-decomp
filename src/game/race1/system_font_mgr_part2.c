/* game/race1/system_font_mgr_part2.c  0x80073AF0-0x80073B08. File name and borders are suggestions; see docs/regions/race1.md. */
#include "wb/race1.h"


/* 80073AF0 size 0x18 likely: FontMgr_PrintAlignedZ with depth -0.39 | live: ran only where expected */
#pragma cplusplus on
extern "C" {
f32 FontMgr_PrintAlignedZ(void *self, s32 wrap, u32 color, f32 left, f32 y, f32 z, f32 right, f32 width, s32 fontKind, const char *text);

/* Prints a text centred between left and right, at the usual depth. Returns the x where the last line would end
 * without the centring. */
f32 FontMgr_PrintAligned(void *self, s32 wrap, u32 color, f32 left, f32 y, f32 right, f32 width, s32 fontKind, const char *text) {
    f32 z = -0.39f;

    return FontMgr_PrintAlignedZ(self, wrap, color, left, y, z, right, width, fontKind, text);
}
}
#pragma cplusplus reset
