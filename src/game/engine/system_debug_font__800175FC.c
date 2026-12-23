/* game/engine/system_debug_font__800175FC.c: DebugFont_Draw. Belongs to game/engine/system_debug_font.c, kept apart because its declarations differ from its neighbours'. */
/* 800175FC size 0xE20 proven: prints queued entries with an nw4r text writer */
#include "wb/engine.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
extern "C" {
struct Color { /* nw4r::ut::Color */
    u8 r, g, b, a;
    Color(u32 color) { *(u32 *)this = color; }
};
struct Font { u8 unk0[0x1C]; }; /* nw4r::ut::ResFont */
struct TextWriter { /* nw4r::ut::TextWriterBase<char> */
    u8 unk0[0x18];
    u32 textColor; /* 0x18, Color */
    u8 unk1C[0x8];
    f32 scaleX, scaleY; /* 0x24 */
    f32 cursorX, cursorY, cursorZ; /* 0x2C */
    u8 unk38[0xB];
    u8 isWidthFixed; /* 0x43 */
    f32 fixedWidth; /* 0x44 */
    const Font *font; /* 0x48 */
    f32 widthLimit; /* 0x4C */
    u8 unk50[0xC];
    u32 drawFlag; /* 0x5C */
};
struct FontEntry {
    f32 x; /* 0x000, in characters */
    f32 y; /* 0x004 */
    f32 z; /* 0x008 */
    f32 scale; /* 0x00C */
    u32 color; /* 0x010 */
    char text[0x100]; /* 0x014 */
};
struct DebugFontView {
    s32 count; /* 0x00000 */
    FontEntry entries[512]; /* 0x00004 */
    u8 enabled; /* 0x22804 */
    TextWriter *textWriter; /* 0x22808 */
    Font *font; /* 0x2280C */
    void *file; /* 0x22810 */
    u8 ready; /* 0x22814 */
    char *buffer; /* 0x22818 */
};
extern const char lbl_80267864[], lbl_80267898[]; /* this, "CharWriter.h" */
extern const char lbl_8026781C[], lbl_80267854[]; /* font, "CharWriter.h" */
extern const char lbl_802677D0[], lbl_80267808[]; /* buffer, "TextWriterBase.h" */
extern const char lbl_80267788[], lbl_802677BC[]; /* size, "TextWriterBase.h" */
extern const char lbl_80267740[], lbl_80267774[]; /* this, "TextWriterBase.h" */
extern const char lbl_80267930[], lbl_80267964[]; /* this, "CharWriter.h" */
extern const char lbl_802676F8[], lbl_8026772C[]; /* this, "TextWriterBase.h" */
extern const char lbl_802678EC[], lbl_80267920[]; /* this, "CharWriter.h" */
extern const char lbl_80267974[], lbl_802679A8[]; /* this, "CharWriter.h" */
extern const char lbl_802676B0[], lbl_802676E4[]; /* this, "TextWriterBase.h" */
extern const char lbl_80267668[], lbl_8026769C[]; /* str, "TextWriterBase.h" */
extern char *lbl_803B2928; /* TextWriterBase<char>::mFormatBuffer */
extern u32 lbl_803B1E18; /* TextWriterBase<char>::mFormatBufferSize */
void Panic__Q24nw4r2dbFPCciPCce(const char *file, s32 line, const char *format, ...);
s32 File_GetStatus(void *self);
void *File_GetData(void *self);
void nw4r_ut_ResFont_SetResource(Font *self, void *data);
u32 fn_800185A4(void); /* size of the format buffer */
void *operator_new_array(u32 size, s32 heap);
void GXGetCullMode(s32 *mode);
void GXSetCullMode(s32 mode);
void C_MTXOrtho(f32 mtx[4][4], f32 top, f32 bottom, f32 left, f32 right, f32 nearZ, f32 farZ);
void GXSetProjection(const f32 mtx[4][4], s32 type);
void PSMTXIdentity(f32 mtx[3][4]);
void GXLoadPosMtxImm(const f32 mtx[3][4], u32 id);
void GXSetCurrentMtx(u32 id);
void GXSetAlphaCompare(s32 func0, u8 ref0, s32 op, s32 func1, u8 ref1);
void GXSetZMode(u8 enable, s32 func, u8 update);
void SetupGX__Q34nw4r2ut10CharWriterFv(TextWriter *self);
void SetTextColor__Q34nw4r2ut10CharWriterFQ34nw4r2ut5Color(TextWriter *self, Color color);
f32 nw4r_ut_TextWriterBase_Print(TextWriter *self, const char *str, s32 length);
u32 strlen(const char *str);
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

#define CHECK_POINTER(p, file, line, message)                  \
    if (!IsValidPointer(p)) {                                  \
        Panic__Q24nw4r2dbFPCciPCce(file, line, message, p);    \
    }

static inline void SetFont(TextWriter *self, const Font &font) {
    CHECK_POINTER(self, lbl_80267898, 0x41, lbl_80267864);
    CHECK_POINTER(&font, lbl_80267854, 0x42, lbl_8026781C);
    self->font = &font;
}
static inline void SetBuffer(char *buffer, u32 size) {
    CHECK_POINTER(buffer, lbl_80267808, 0x120, lbl_802677D0);
    if (!(size >= 1)) {
        Panic__Q24nw4r2dbFPCciPCce(lbl_802677BC, 0x121, lbl_80267788, size, 1);
    }
    lbl_803B2928 = buffer;
    lbl_803B1E18 = size;
}
static inline void SetDrawFlag(TextWriter *self, u32 flag) {
    CHECK_POINTER(self, lbl_80267774, 0x8B, lbl_80267740);
    self->drawFlag = flag;
}
static inline void EnableFixedWidth(TextWriter *self, u8 enable) {
    self->isWidthFixed = enable;
}
static inline void SetFixedWidth(TextWriter *self, f32 width) {
    CHECK_POINTER(self, lbl_80267964, 0xEB, lbl_80267930);
    self->fixedWidth = width;
}
static inline void SetWidthLimit(TextWriter *self, f32 limit) {
    CHECK_POINTER(self, lbl_8026772C, 0x7B, lbl_802676F8);
    self->widthLimit = limit;
}
static inline void SetScale(TextWriter *self, f32 scale) {
    CHECK_POINTER(self, lbl_80267920, 0xB2, lbl_802678EC);
    self->scaleX = scale;
    self->scaleY = scale;
}
static inline void SetCursor(TextWriter *self, f32 x, f32 y, f32 z) {
    CHECK_POINTER(self, lbl_802679A8, 0x102, lbl_80267974);
    self->cursorX = x;
    self->cursorY = y;
    self->cursorZ = z;
}
static inline f32 Print(TextWriter *self, const char *str) {
    CHECK_POINTER(self, lbl_802676E4, 0x100, lbl_802676B0);
    CHECK_POINTER(str, lbl_8026769C, 0x101, lbl_80267668);
    return nw4r_ut_TextWriterBase_Print(self, str, strlen(str));
}
/* prints the queued lines; the font is taken over as soon as its file is loaded */
void DebugFont_Draw(DebugFontView *self, u32 width, u32 height) {
    f32 projection[4][4];
    f32 mtx[3][4];
    s32 cullMode;

    if (!self->enabled) {
        return;
    }
    if (!self->ready) {
        if (File_GetStatus(self->file) != 0) {
            return;
        }
        self->ready = 1;
        nw4r_ut_ResFont_SetResource(self->font, File_GetData(self->file));
        SetFont(self->textWriter, *self->font);
        u32 size = fn_800185A4();
        self->buffer = (char *)operator_new_array(size, 0);
        SetBuffer(self->buffer, size);
    }
    GXGetCullMode(&cullMode);
    GXSetCullMode(0);
    C_MTXOrtho(projection, 0.0f, height, 0.0f, width, 0.0f, 1.0f);
    GXSetProjection(projection, 1);
    PSMTXIdentity(mtx);
    GXLoadPosMtxImm(mtx, 0);
    GXSetCurrentMtx(0);
    SetFont(self->textWriter, *self->font);
    SetupGX__Q34nw4r2ut10CharWriterFv(self->textWriter);
    SetDrawFlag(self->textWriter, 0);
    EnableFixedWidth(self->textWriter, 1);
    SetFixedWidth(self->textWriter, 8.0f);
    SetWidthLimit(self->textWriter, 340282350000000000000000000000000000000.0f);
    GXSetAlphaCompare(7, 0, 1, 0, 0);
    GXSetZMode(1, 3, 1);
    for (s32 i = 0; i < self->count; i++) {
        f32 x = 8.0f * self->entries[i].x + 32.0f;
        f32 y = 16.0f * self->entries[i].y + 22.0f;
        f32 z = self->entries[i].z;

        SetTextColor__Q34nw4r2ut10CharWriterFQ34nw4r2ut5Color(self->textWriter, Color(self->entries[i].color));
        SetScale(self->textWriter, self->entries[i].scale);
        SetCursor(self->textWriter, x, y, z);
        Print(self->textWriter, self->entries[i].text);
    }
    self->count = 0;
    GXSetCullMode(cullMode);
}
}
#pragma cplusplus reset
