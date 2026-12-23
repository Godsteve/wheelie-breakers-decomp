/* game/race1/system_font_mgr__80073B08.c: FontMgr_PrintAlignedZ. Belongs to game/race1/system_font_mgr.c, kept apart because its declarations differ from its neighbours'. */
/* 80073B08 size 0xE70 tested: adds text, then moves every new line to centre it | live: main menu, off: only the centred texts (title, buttons) disappear, the help line stays */
#include "wb/race1.h"

typedef struct FontWriter FontWriter; /* nw4r::ut::TextWriterBase */
typedef struct FontMgrSlot {
    FontWriter *writer; /* 0x0 */
    void *resFont; /* 0x4 nw4r::ut::ResFont */
    void *file; /* 0x8 */
    void *buf; /* 0xC */
    u8 ready; /* 0x10 */
} FontMgrSlot; /* size 0x14 */
typedef struct FontMgr {
    s32 lineCount; /* 0x0 */
    s32 rubyCount; /* 0x4 */
    FontLine lines[256]; /* 0x8 */
    FontLine rubyLines[256]; /* 0x21C08 */
    u8 unk43808[0x4];
    FontMgrSlot mainSlot; /* 0x4380C */
    void *debugFont[4]; /* 0x43820 */
    FontMgrSlot slot3; /* 0x43830 */
    FontMgrSlot slot1; /* 0x43844 */
    FontMgrSlot slot2; /* 0x43858 */
    u8 unk4386C[0x25C];
    s32 rubyGap; /* 0x43AC8 distance from a ruby line to its text line */
} FontMgr;
extern const char lbl_802684B0[]; /* "NW4R:Pointer Error\nstr(=%p) is not valid pointer." */
extern const char lbl_802684E4[]; /* "TextWriterBase.h" */
extern const char lbl_802684F8[]; /* "NW4R:Pointer Error\nthis(=%p) is not valid pointer." */
extern const char lbl_8026852C[]; /* "TextWriterBase.h" */
u32 strlen(const char *s);
f32 nw4r_ut_TextWriterBase_CalcStringWidth(FontWriter *self, const char *str, s32 length);
void Panic__Q24nw4r2dbFPCciPCce(const char *file, s32 line, const char *format, ...);

/* true for addresses in cached or uncached MEM1, MEM2 or the locked cache */
#define IS_VALID_POINTER(p)                    \
    (((u32) (p) & 0xFF000000) == 0x80000000 || \
     ((u32) (p) & 0xFF800000) == 0x81000000 || \
     ((u32) (p) & 0xF8000000) == 0x90000000 || \
     ((u32) (p) & 0xFF000000) == 0xC0000000 || \
     ((u32) (p) & 0xFF800000) == 0xC1000000 || \
     ((u32) (p) & 0xF8000000) == 0xD0000000 || \
     ((u32) (p) & 0xFFFFC000) == 0xE0000000)

#pragma dont_inline off
#pragma inline_depth(8)
static inline s32 IsValidPointer(const void *p) {
    return IS_VALID_POINTER(p);
}
static inline f32 FontWriter_CalcStringWidth(FontWriter *self, const char *str) {
    if (!IsValidPointer(self)) {
        Panic__Q24nw4r2dbFPCciPCce(lbl_8026852C, 212, lbl_802684F8, self);
    }
    if (!IsValidPointer(str)) {
        Panic__Q24nw4r2dbFPCciPCce(lbl_802684E4, 213, lbl_802684B0, str);
    }
    return nw4r_ut_TextWriterBase_CalcStringWidth(self, str, strlen(str));
}

static inline f32 GetStringWidth(FontMgr *self, const char *str, s32 kind) {
    switch (kind) {
    case 0:
        return FontWriter_CalcStringWidth(self->mainSlot.writer, str);
    case 3:
        return FontWriter_CalcStringWidth(self->slot3.writer, str);
    case 1:
        return FontWriter_CalcStringWidth(self->slot1.writer, str);
    case 2:
        return FontWriter_CalcStringWidth(self->slot2.writer, str);
    }
    return 0.0f;
}

f32 FontMgr_AddText(FontMgr *self, s32 wrap, u32 color, f32 x, f32 y, f32 z, f32 width, s32 fontKind, const char *text);

/* adds the text and centres every new line between left and right; returns the x where the last line would end
 * without the centring */
f32 FontMgr_PrintAlignedZ(FontMgr *self, s32 wrap, f32 left, f32 y, f32 z, f32 right, f32 width, u32 color, s32 fontKind, const char *text) {
    s32 offsets[512];
    f32 lineY[512];
    f32 space;
    f32 end;
    f32 curY;
    s32 count;
    s32 found;
    s32 i;
    s32 last;
    s32 start;
    s32 line;
    s32 j;
    s32 ruby;

    line = self->lineCount;
    ruby = self->rubyCount;
    space = right - left;
    end = FontMgr_AddText(self, wrap, color, left, y, z, width, fontKind, text);
    if (wrap == 0) {
        f32 offset = (space - (end - left)) / 2.0f;

        for (j = line; j < self->lineCount + 1; j++) {
            self->lines[j].x += offset;
        }
        for (j = ruby; j < self->rubyCount + 1; j++) {
            self->rubyLines[j].x += offset;
        }
    } else {
        count = 0;
        start = line;
        found = 0;
        curY = self->lines[start].y;
        self->lines[self->lineCount].y = 1024.0f; /* larger than every line, ends the last group */
        for (i = start + 1; i < self->lineCount + 1; i++) {
            if (curY < self->lines[i].y) {
                f32 offset;

                last = i - 1;
                end = self->lines[last].x;
                end += GetStringWidth(self, self->lines[last].text, fontKind);
                offset = (space - (end - left)) / 2.0f;
                offsets[count] = offset;
                lineY[count] = self->lines[last].y;
                count++;
                for (j = start; j < last + 1; j++) {
                    self->lines[j].x += offset;
                }
                curY = self->lines[i].y;
                start = i;
            }
        }
        /* a ruby line moves with the text line below it */
        start = ruby;
        self->rubyLines[self->rubyCount].y = 1024.0f;
        curY = self->rubyLines[start].y;
        for (i = start + 1; i < self->rubyCount + 1; i++) {
            if (curY < self->rubyLines[i].y) {
                last = i - 1;
                for (j = 0; j < count; j++) {
                    if (self->rubyGap + self->rubyLines[last].y == lineY[j]) {
                        found = j;
                        break;
                    }
                }
                for (j = start; j < last + 1; j++) {
                    self->rubyLines[j].x += offsets[found];
                }
                curY = self->rubyLines[i].y;
                start = i;
            }
        }
    }
    return end;
}
