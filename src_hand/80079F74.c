typedef struct FontWriter FontWriter; /* nw4r::ut::TextWriterBase */
typedef struct FontMgrSlot {
    FontWriter *writer; /* 0x0 */
    void *resFont; /* 0x4 nw4r::ut::ResFont */
    void *file; /* 0x8 */
    void *buf; /* 0xC */
    u8 ready; /* 0x10 */
} FontMgrSlot; /* size 0x14 */
typedef struct FontMgr {
    u8 unk0[0x4380C]; /* collected lines */
    FontMgrSlot mainSlot; /* 0x4380C */
    void *debugFont[4]; /* 0x43820 */
    FontMgrSlot slot3; /* 0x43830 */
    FontMgrSlot slot1; /* 0x43844 */
    FontMgrSlot slot2; /* 0x43858 */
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

/* Returns the width of a text in the given font. An unknown font number gives 0. */
f32 FontMgr_CalcStringWidth(FontMgr *self, const char *str, s32 kind) {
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
