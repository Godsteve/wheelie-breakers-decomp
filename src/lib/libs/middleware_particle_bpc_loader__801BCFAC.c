/* lib/libs/middleware_particle_bpc_loader__801BCFAC.c: Bph_CheckVersion. Belongs to lib/libs/middleware_particle_bpc_loader.c, kept apart because its declarations differ from its neighbours'. */
/* 801BCFAC size 0xDC likely: position in the library object order, behaviour and call structure */
#include "wb/libs.h"

#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4f.h"

/* start of every definition block */
typedef struct BpcHeader {
    /* 0x00 */ u32 type;
    /* 0x04 */ u32 flags;
    /* 0x08 */ u32 unk8;
} BpcHeader;

static inline s32 BpcHeader_Init(BpcHeader *self, u32 type) {
    if (self == NULL) {
        return 0;
    }
    self->type = type;
    self->flags = 0;
    self->unk8 = 0;
    return 1;
}

extern const char lbl_802624F8[];
char *strstr(const char *text, const char *pattern);
int strcmp(const char *a, const char *b);

/* Finds out what kind of line of a .bph text file this is: 0 "bph" (version), 1 "BPC = " (effect file), 2 "TEX
 * = " (texture), 3 "PUSH_Z_BUFF = ", 4 "FPS = ", 5 empty line, 6 unknown. */
s32 Bph_CheckVersion(const char *line) {
    if (strstr(line, lbl_802624F8) != NULL) {
        return 0;
    }
    if (strstr(line, lbl_802624F8 + 4) != NULL) {
        return 1;
    }
    if (strstr(line, lbl_802624F8 + 0xB) != NULL) {
        return 2;
    }
    if (strstr(line, lbl_802624F8 + 0x12) != NULL) {
        return 3;
    }
    if (strstr(line, lbl_802624F8 + 0x21) != NULL) {
        return 4;
    }
    return strcmp(line, lbl_802624F8 + 0x28) == 0 ? 5 : 6;
}
