extern const char lbl_802684B0[]; /* "NW4R:Pointer Error\nstr(=%p) is not valid pointer." */
extern const char lbl_802684E4[]; /* "TextWriterBase.h" */
extern const char lbl_802684F8[]; /* "NW4R:Pointer Error\nthis(=%p) is not valid pointer." */
extern const char lbl_8026852C[]; /* "TextWriterBase.h" */
u32 strlen(const char *str);
f32 nw4r_ut_TextWriterBase_CalcStringWidth(void *self, const char *str, s32 length);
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

/* nw4r::ut::TextWriterBase::CalcStringWidth(const char *) */
f32 TextWriter_CalcStringWidth(void *self, const char *str) {
    if (!IsValidPointer(self)) {
        Panic__Q24nw4r2dbFPCciPCce(lbl_8026852C, 212, lbl_802684F8, self);
    }
    if (!IsValidPointer(str)) {
        Panic__Q24nw4r2dbFPCciPCce(lbl_802684E4, 213, lbl_802684B0, str);
    }
    return nw4r_ut_TextWriterBase_CalcStringWidth(self, str, strlen(str));
}
