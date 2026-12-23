/* game/race2/system_font_mgr_2__8007A8A8.c: FontMgr_LoadFont. Belongs to game/race2/system_font_mgr_2.c, kept apart because its declarations differ from its neighbours'. */
/* 8007A8A8 size 0x710 proven: loads /DebugFont/font11_LZ.bin and the other fonts by kind, CharWriter.h assert */
#include "wb/race2.h"

typedef struct FontWriter {
    u8 unk0[0x24];
    f32 scaleX; /* 0x24 */
    f32 scaleY; /* 0x28 */
    u8 unk2C[0x38];
} FontWriter; /* size 0x64 nw4r::ut::TextWriterBase */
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
    u8 unk4386C[0x264];
    u8 isWide; /* 0x43AD0 */
} FontMgr;
extern const char sFontPath[][0x19];
extern const char lbl_80268540[]; /* "NW4R:Pointer Error\nthis(=%p) is not valid pointer." */
extern const char lbl_80268574[]; /* "CharWriter.h" */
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

static inline void *new_File(const char *path) {
    void *p = operator_new(0x10C, 0);

    if (p != NULL) {
        p = File_ctorEx(p, path, 0, 1, 1);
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


#define LOAD_SLOT(slot, path)                          \
    (slot).file = new_File(path);                      \
    (slot).resFont = new_Font();                       \
    (slot).writer = new_Writer();                      \
    if (self->isWide) {                                \
        FontWriter_SetScale((slot).writer, 0.75f, 1.0f); \
    }

/* starts loading one of the fonts; the font of kind 1 brings kind 3 with it */
void FontMgr_LoadFont(FontMgr *self, s32 kind) {
    switch (kind) {
    case 0:
        if (self->mainSlot.file == NULL) {
            LOAD_SLOT(self->mainSlot, sFontPath[3]);
        }
        break;
    case 3:
        if (self->slot3.file == NULL) {
            LOAD_SLOT(self->slot3, sFontPath[4]);
        }
        break;
    case 1:
        if (self->slot1.file == NULL) {
            LOAD_SLOT(self->slot1, sFontPath[5]);
        }
        FontMgr_LoadFont(self, 3);
        break;
    case 2:
        if (self->slot2.file == NULL) {
            LOAD_SLOT(self->slot2, sFontPath[6]);
        }
        break;
    }
}
