/* game/race1/system_font_mgr__8007621C.c: FontMgr_Flush. Belongs to game/race1/system_font_mgr.c, kept apart because its declarations differ from its neighbours'. */
/* 8007621C size 0x3D58 tested: draws all collected lines with nw4r TextWriter, frees and clears the lists | live: main menu, off: every text disappears, although all are still added */
#include "wb/race1.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
extern "C" {
struct Color { /* nw4r::ut::Color */
    u8 r, g, b, a;
    Color(u32 color) { *(u32 *)this = color; }
};
struct Font { /* nw4r::ut::ResFont */
    virtual ~Font();
    virtual s32 GetWidth() const;
    virtual s32 GetHeight() const;
    u8 unk4[0x18];
};
/* graphics manager, only the size of the screen */
struct GraphicsScreen {
    u8 unk0[0x1A];
    u16 width; /* 0x1A */
    u16 height; /* 0x1C */
};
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
/* one font of the manager */
struct FontMgrSlot {
    TextWriter *writer; /* 0x0 */
    Font *font; /* 0x4 */
    void *file; /* 0x8 */
    char *buffer; /* 0xC */
    u8 ready; /* 0x10 */
}; /* size 0x14 */
struct FontSize {
    s32 width; /* 0x0 */
    s32 height; /* 0x4 */
};
/* lines that are only drawn inside a rectangle of the screen */
struct FontScissor {
    s32 endLine; /* 0x0 */
    s32 firstLine; /* 0x4 */
    s32 x; /* 0x8 */
    s32 y; /* 0xC */
    s32 width; /* 0x10 */
    s32 height; /* 0x14 */
}; /* size 0x18 */
struct FontMgrView {
    s32 lineCount; /* 0x0 */
    s32 rubyCount; /* 0x4 */
    FontLine lines[256]; /* 0x8 */
    FontLine rubyLines[256]; /* 0x21C08 */
    u8 visible; /* 0x43808 */
    u8 rubyReady; /* 0x43809 */
    FontMgrSlot mainSlot; /* 0x4380C */
    TextWriter *rubyWriter; /* 0x43820 */
    Font *rubyFont; /* 0x43824 */
    void *rubyFile; /* 0x43828 */
    char *rubyBuffer; /* 0x4382C */
    FontMgrSlot slot3; /* 0x43830 */
    FontMgrSlot slot1; /* 0x43844 */
    FontMgrSlot slot2; /* 0x43858 */
    u8 unk4386C[0x238];
    FontSize mainSize; /* 0x43AA4 */
    FontSize size3; /* 0x43AAC */
    FontSize size1; /* 0x43AB4 */
    FontSize size2; /* 0x43ABC */
    FontSize rubySize; /* 0x43AC4 */
    f32 lineX; /* 0x43ACC */
    u8 isNarrow; /* 0x43AD0 narrow letters, for the 16:9 picture */
    s32 scissorCount; /* 0x43AD4 */
    s32 unk43AD8;
    FontScissor scissors[1]; /* 0x43ADC number not known */
};
extern const char lbl_80267864[], lbl_80267898[]; /* this, "CharWriter.h" */
extern const char lbl_8026781C[], lbl_80267854[]; /* font, "CharWriter.h" */
extern const char lbl_802677D0[], lbl_80267808[]; /* buffer, "TextWriterBase.h" */
extern const char lbl_80267788[], lbl_802677BC[]; /* size, "TextWriterBase.h" */
extern const char lbl_80267740[], lbl_80267774[]; /* this, "TextWriterBase.h" */
extern const char lbl_802676F8[], lbl_8026772C[]; /* this, "TextWriterBase.h" */
extern const char lbl_80267974[], lbl_802679A8[]; /* this, "CharWriter.h" */
extern const char lbl_802676B0[], lbl_802676E4[]; /* this, "TextWriterBase.h" */
extern const char lbl_80267668[], lbl_8026769C[]; /* str, "TextWriterBase.h" */
extern const char lbl_80268540[], lbl_80268574[]; /* this, "CharWriter.h" */
extern GraphicsScreen *g_graphics;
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
void GXSetScissor(u32 left, u32 top, u32 width, u32 height);
void *memset(void *dst, int value, u32 size);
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
static inline void SetWidthLimit(TextWriter *self, f32 limit) {
    CHECK_POINTER(self, lbl_8026772C, 0x7B, lbl_802676F8);
    self->widthLimit = limit;
}
static inline void SetScale(TextWriter *self, f32 x, f32 y) {
    CHECK_POINTER(self, lbl_80268574, 0xAB, lbl_80268540);
    self->scaleX = x;
    self->scaleY = y;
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
/* prints the collected lines and empties the list; a font is taken over as soon as its file is loaded */
void FontMgr_Flush(FontMgrView *self, u32 width, u32 height) {
    f32 projection[4][4];
    f32 mtx[3][4];
    s32 cullMode;

    if (!self->visible) {
        return;
    }
    if (!self->rubyReady) {
        if (File_GetStatus(self->rubyFile) != 0) {
            return;
        }
        self->rubyReady = 1;
        nw4r_ut_ResFont_SetResource(self->rubyFont, File_GetData(self->rubyFile));
        SetFont(self->rubyWriter, *self->rubyFont);
        u32 size = fn_800185A4();
        self->rubyBuffer = (char *)operator_new_array(size, 0);
        SetBuffer(self->rubyBuffer, size);
        if (self->isNarrow) {
            SetScale(self->rubyWriter, 0.75f, 1.0f);
        }
        self->rubySize.width = self->rubyFont->GetWidth();
        self->rubySize.height = self->rubyFont->GetHeight();
    }
    if (!self->mainSlot.ready && self->mainSlot.file != NULL) {
        if (File_GetStatus(self->mainSlot.file) != 0) {
            return;
        }
        self->mainSlot.ready = 1;
        nw4r_ut_ResFont_SetResource(self->mainSlot.font, File_GetData(self->mainSlot.file));
        SetFont(self->mainSlot.writer, *self->mainSlot.font);
        u32 size = fn_800185A4();
        self->mainSlot.buffer = (char *)operator_new_array(size, 0);
        SetBuffer(self->mainSlot.buffer, size);
        if (self->isNarrow) {
            SetScale(self->mainSlot.writer, 0.75f, 1.0f);
        }
        self->mainSize.width = self->mainSlot.font->GetWidth();
        self->mainSize.height = self->mainSlot.font->GetHeight();
    }
    if (!self->slot3.ready && self->slot3.file != NULL) {
        if (File_GetStatus(self->slot3.file) != 0) {
            return;
        }
        self->slot3.ready = 1;
        nw4r_ut_ResFont_SetResource(self->slot3.font, File_GetData(self->slot3.file));
        SetFont(self->slot3.writer, *self->slot3.font);
        u32 size = fn_800185A4();
        self->slot3.buffer = (char *)operator_new_array(size, 0);
        SetBuffer(self->slot3.buffer, size);
        if (self->isNarrow) {
            SetScale(self->slot3.writer, 0.75f, 1.0f);
        }
        self->size3.width = self->slot3.font->GetWidth();
        self->size3.height = self->slot3.font->GetHeight();
    }
    if (!self->slot1.ready && self->slot1.file != NULL) {
        if (File_GetStatus(self->slot1.file) != 0) {
            return;
        }
        self->slot1.ready = 1;
        nw4r_ut_ResFont_SetResource(self->slot1.font, File_GetData(self->slot1.file));
        SetFont(self->slot1.writer, *self->slot1.font);
        u32 size = fn_800185A4();
        self->slot1.buffer = (char *)operator_new_array(size, 0);
        SetBuffer(self->slot1.buffer, size);
        if (self->isNarrow) {
            SetScale(self->slot1.writer, 0.75f, 1.0f);
        }
        self->size1.width = self->slot1.font->GetWidth();
        self->size1.height = self->slot1.font->GetHeight();
    }
    if (!self->slot2.ready && self->slot2.file != NULL) {
        if (File_GetStatus(self->slot2.file) != 0) {
            return;
        }
        self->slot2.ready = 1;
        nw4r_ut_ResFont_SetResource(self->slot2.font, File_GetData(self->slot2.file));
        SetFont(self->slot2.writer, *self->slot2.font);
        u32 size = fn_800185A4();
        self->slot2.buffer = (char *)operator_new_array(size, 0);
        SetBuffer(self->slot2.buffer, size);
        if (self->isNarrow) {
            SetScale(self->slot2.writer, 0.75f, 1.0f);
        }
        self->size2.width = self->slot2.font->GetWidth();
        self->size2.height = self->slot2.font->GetHeight();
    }

    GXGetCullMode(&cullMode);
    GXSetCullMode(0);
    C_MTXOrtho(projection, 0.0f, height, 0.0f, width, 0.0f, 1.0f);
    GXSetProjection(projection, 1);
    PSMTXIdentity(mtx);
    GXLoadPosMtxImm(mtx, 0);
    GXSetCurrentMtx(0);
    if (self->mainSlot.ready) {
        SetFont(self->mainSlot.writer, *self->mainSlot.font);
        SetupGX__Q34nw4r2ut10CharWriterFv(self->mainSlot.writer);
        SetDrawFlag(self->mainSlot.writer, 0);
        SetWidthLimit(self->mainSlot.writer, 340282350000000000000000000000000000000.0f);
    }
    if (self->slot3.ready) {
        SetFont(self->slot3.writer, *self->slot3.font);
        SetupGX__Q34nw4r2ut10CharWriterFv(self->slot3.writer);
        SetDrawFlag(self->slot3.writer, 0);
        SetWidthLimit(self->slot3.writer, 340282350000000000000000000000000000000.0f);
    }
    if (self->slot1.ready) {
        SetFont(self->slot1.writer, *self->slot1.font);
        SetupGX__Q34nw4r2ut10CharWriterFv(self->slot1.writer);
        SetDrawFlag(self->slot1.writer, 0);
        SetWidthLimit(self->slot1.writer, 340282350000000000000000000000000000000.0f);
    }
    if (self->slot2.ready) {
        SetFont(self->slot2.writer, *self->slot2.font);
        SetupGX__Q34nw4r2ut10CharWriterFv(self->slot2.writer);
        SetDrawFlag(self->slot2.writer, 0);
        SetWidthLimit(self->slot2.writer, 340282350000000000000000000000000000000.0f);
    }
    SetFont(self->rubyWriter, *self->rubyFont);
    SetupGX__Q34nw4r2ut10CharWriterFv(self->rubyWriter);
    SetDrawFlag(self->rubyWriter, 0);
    SetWidthLimit(self->rubyWriter, 340282350000000000000000000000000000000.0f);
    GXSetAlphaCompare(7, 0, 1, 0, 0);
    GXSetZMode(1, 3, 1);

    for (s32 i = 0; i < self->lineCount; i++) {
        s32 clipped = 0;

        for (s32 j = 0; j < self->scissorCount; j++) {
            if (self->scissors[j].firstLine <= i && self->scissors[j].endLine > i) {
                GXSetScissor(self->scissors[j].x, self->scissors[j].y, self->scissors[j].width, self->scissors[j].height);
                clipped = 1;
                break;
            }
        }
        u32 color = self->lines[i].color;
        switch (self->lines[i].fontKind) {
        case 0:
            SetTextColor__Q34nw4r2ut10CharWriterFQ34nw4r2ut5Color(self->mainSlot.writer, Color(color));
            SetCursor(self->mainSlot.writer, self->lines[i].x, self->lines[i].y, self->lines[i].z);
            Print(self->mainSlot.writer, self->lines[i].text);
            break;
        case 3:
            SetTextColor__Q34nw4r2ut10CharWriterFQ34nw4r2ut5Color(self->slot3.writer, Color(color));
            SetCursor(self->slot3.writer, self->lines[i].x, self->lines[i].y, self->lines[i].z);
            Print(self->slot3.writer, self->lines[i].text);
            break;
        case 1:
            SetTextColor__Q34nw4r2ut10CharWriterFQ34nw4r2ut5Color(self->slot1.writer, Color(color));
            SetCursor(self->slot1.writer, self->lines[i].x, self->lines[i].y, self->lines[i].z);
            Print(self->slot1.writer, self->lines[i].text);
            break;
        case 2:
            SetTextColor__Q34nw4r2ut10CharWriterFQ34nw4r2ut5Color(self->slot2.writer, Color(color));
            SetCursor(self->slot2.writer, self->lines[i].x, self->lines[i].y, self->lines[i].z);
            Print(self->slot2.writer, self->lines[i].text);
            break;
        }
        if (clipped) {
            GXSetScissor(0, 0, g_graphics->width, g_graphics->height);
        }
    }
    for (s32 i = 0; i < self->rubyCount; i++) {
        SetTextColor__Q34nw4r2ut10CharWriterFQ34nw4r2ut5Color(self->rubyWriter, Color(self->rubyLines[i].color));
        SetCursor(self->rubyWriter, self->rubyLines[i].x, self->rubyLines[i].y, self->rubyLines[i].z);
        Print(self->rubyWriter, self->rubyLines[i].text);
    }
    for (s32 i = 0; i < self->lineCount; i++) {
        memset(self->lines[i].text, 0, sizeof(self->lines[i].text));
    }
    for (s32 i = 0; i < self->rubyCount; i++) {
        memset(self->rubyLines[i].text, 0, sizeof(self->rubyLines[i].text));
    }
    self->lineCount = 0;
    self->rubyCount = 0;
    self->scissorCount = 0;
    GXSetCullMode(cullMode);
}
}
#pragma cplusplus reset
