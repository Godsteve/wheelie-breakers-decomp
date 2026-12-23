/* game/race1/system_font_mgr__800738C8.c: FontMgr_Init. Belongs to game/race1/system_font_mgr.c, kept apart because its declarations differ from its neighbours'. */
/* 800738C8 size 0x228 proven: loads font11_LZ.bin, creates ResFont and TextWriter, wide screen scale 0.75 */
#include "wb/race1.h"

#define GLYPH_BUFFER_SIZE 0x21C00
typedef struct FontWriter {
    u8 unk0[0x24];
    f32 scaleX; /* 0x24 */
    f32 scaleY; /* 0x28 */
    u8 unk2C[0x38];
} FontWriter; /* size 0x64 nw4r::ut::TextWriterBase */
typedef struct FontMgr {
    s32 printCount; /* 0x0 */
    s32 unk4; /* 0x4 */
    u8 unk8[2][GLYPH_BUFFER_SIZE]; /* 0x8 */
    u8 unk43808; /* 0x43808 */
    u8 unk43809; /* 0x43809 */
    u8 unk4380A[0x16];
    FontWriter *writer; /* 0x43820 */
    void *font; /* 0x43824 nw4r::ut::ResFont */
    void *fontFile; /* 0x43828 */
    u8 unk4382C[0x26C];
    s32 unk43A98; /* 0x43A98 */
    u8 unk43A9C[0x34];
    u8 isWide; /* 0x43AD0 */
    s32 clipCount; /* 0x43AD4 */
} FontMgr;
typedef struct Graphics {
    u8 unk0[0x18];
    u8 isWide; /* 0x18 */
} Graphics;
extern Graphics *g_graphics;
extern const char sFontPath[];
extern const char lbl_80268540[]; /* "NW4R:Pointer Error\nthis(=%p) is not valid pointer." */
extern const char lbl_80268574[]; /* "CharWriter.h" */
void *memset(void *dst, s32 value, u32 size);
void *operator_new(u32 size, s32 heap);
void *File_ctorEx(void *self, const char *path, u8 useMEM2, u8 compressed, s8 priority);
void *nw4r_ut_ResFont_ctor(void *self);
void *nw4r_ut_TextWriterBase_ctor(void *self);
void FontMgr_LoadFont(FontMgr *self, s32 font);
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
static inline void FontWriter_SetScale(FontWriter *self, f32 x, f32 y) {
    if (!IsValidPointer(self)) {
        Panic__Q24nw4r2dbFPCciPCce(lbl_80268574, 171, lbl_80268540, self);
    }
    self->scaleX = x;
    self->scaleY = y;
}

static inline void *new_File(void) {
    void *p = operator_new(0x10C, 0);

    if (p != NULL) {
        p = File_ctorEx(p, sFontPath, 0, 1, 1);
    }
    return p;
}
static inline void *new_Font(void) {
    void *p = operator_new(0x1C, 0);

    if (p != NULL) {
        p = nw4r_ut_ResFont_ctor(p);
    }
    return p;
}
static inline void *new_Writer(void) {
    void *p = operator_new(0x64, 0);

    if (p != NULL) {
        p = nw4r_ut_TextWriterBase_ctor(p);
    }
    return p;
}

/* Sets up the text drawing: empty lists, starts loading the main font and the ruby font, and creates
 * font and writer objects for the ruby font. On a wide
 * screen the letters are 25% narrower, because the picture is stretched later. */
void FontMgr_Init(FontMgr *self, s32 param) {
    self->isWide = g_graphics->isWide;
    self->unk43A98 = param;
    self->printCount = 0;
    self->unk4 = 0;
    memset(self->unk8[0], 0, GLYPH_BUFFER_SIZE);
    memset(self->unk8[1], 0, GLYPH_BUFFER_SIZE);
    FontMgr_LoadFont(self, 0);
    self->fontFile = new_File();
    self->font = new_Font();
    self->writer = new_Writer();
    if (self->isWide) {
        FontWriter_SetScale(self->writer, 0.75f, 1.0f);
    }
    self->unk43809 = 0;
    self->clipCount = 0;
}
