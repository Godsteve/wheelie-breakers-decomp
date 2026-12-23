/* game/engine/system_debug_font_part2.c  0x8001841C-0x800185AC. File name and borders are suggestions; see docs/regions/engine.md. */
#include "wb/engine.h"

void __dl__FPv(s32 arg0);
s32 __dt__Q34nw4r2ut5ColorFv(s32 arg0, s32 arg1);
s32 fn_800185A4(void);
extern s32 lbl_803B1E18;

/* 8001841C size 0x40 likely: trivial destructor registered for a static colour | live: not reached */
s32 __dt__Q34nw4r2ut5ColorFv(s32 arg0, s32 arg1) {
    if ((arg0 != 0) && (arg1 > 0)) {
        __dl__FPv(arg0);
    }
    return arg0;
}

/* 8001845C size 0x148 proven: nw4r ut CharWriter.h assert */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
extern "C" {
struct Color { u8 r, g, b, a; };
struct CharWriter {
    u8 unk0[0x18];
    Color textColor; /* 0x18 */
};
extern const char lbl_802678A8[]; /* "NW4R:Pointer Error\nthis(=%p) is not valid pointer." */
extern const char lbl_802678DC[]; /* "CharWriter.h" */
void Panic__Q24nw4r2dbFPCciPCce(const char *file, s32 line, const char *format, ...);
void UpdateVertexColor__Q34nw4r2ut10CharWriterFv(CharWriter *self);
/* true for addresses in cached or uncached MEM1, MEM2 or the locked cache */
#define IS_VALID_POINTER(p)                    \
    (((u32) (p) & 0xFF000000) == 0x80000000 || \
     ((u32) (p) & 0xFF800000) == 0x81000000 || \
     ((u32) (p) & 0xF8000000) == 0x90000000 || \
     ((u32) (p) & 0xFF000000) == 0xC0000000 || \
     ((u32) (p) & 0xFF800000) == 0xC1000000 || \
     ((u32) (p) & 0xF8000000) == 0xD0000000 || \
     ((u32) (p) & 0xFFFFC000) == 0xE0000000)

static inline s32 IsValidPointer(const void *p) {
    return IS_VALID_POINTER(p);
}
/* Sets the text colour of a character writer (nw4r library) and works out the vertex colours again. The debug
 * check panics on a bad pointer. */
void SetTextColor__Q34nw4r2ut10CharWriterFQ34nw4r2ut5Color(CharWriter *self, Color color) {
    if (!IsValidPointer(self)) {
        Panic__Q24nw4r2dbFPCciPCce(lbl_802678DC, 135, lbl_802678A8, self);
    }
    self->textColor = color;
    UpdateVertexColor__Q34nw4r2ut10CharWriterFv(self);
}
}
#pragma cplusplus reset
#pragma pop

/* 800185A4 size 0x8 none:  | live: ran only where expected */
s32 fn_800185A4(void) {
    return lbl_803B1E18;
}
