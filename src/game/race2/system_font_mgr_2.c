/* game/race2/system_font_mgr_2.c  0x80079F74-0x8007A8A8. File name and borders are suggestions; see docs/regions/race2.md. */
#include "wb/race2.h"

f32 FontMgr_GetLineHeight(void *arg0, s32 arg1, s32 arg2, f32 farg0);

/* 80079F74 size 0x84C proven: NW4R TextWriterBase.h asserts; sums widths with the writer of the chosen font */
#pragma push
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
#pragma pop

/* 8007A7C0 size 0xE8 likely: returns 43AA8/B0/B8/C0 by font kind, optional gap 43AC8 | live: ran only where expected */
f32 FontMgr_GetLineHeight(void *arg0, s32 arg1, s32 arg2, f32 farg0) {
    f32 var_f1;

    var_f1 = farg0;
    switch (arg2) {                                 /* irregular */
    case 0:
        var_f1 = (f32) M2C_FIELD(arg0, s32 *, 0x43AA8);
        break;
    case 3:
        var_f1 = (f32) M2C_FIELD(arg0, s32 *, 0x43AB0);
        break;
    case 1:
        var_f1 = (f32) M2C_FIELD(arg0, s32 *, 0x43AB8);
        break;
    case 2:
        var_f1 = (f32) M2C_FIELD(arg0, s32 *, 0x43AC0);
        break;
    }
    if (arg1 != 0) {
        return var_f1;
    }
    return var_f1 + (f32) M2C_FIELD(arg0, s32 *, 0x43AC8);
}
