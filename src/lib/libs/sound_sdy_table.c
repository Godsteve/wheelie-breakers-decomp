/* lib/libs/sound_sdy_table.c  0x801F0814-0x801F0824. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

u32 Sdy_GetIdCategory(u32 arg0);
s32 Sdy_GetIdNumber(s32 arg0);

/* 801F0814 size 0x8 likely: returns top 4 bits */
u32 Sdy_GetIdCategory(u32 arg0) {
    return arg0 >> 0x1CU;
}

/* 801F081C size 0x8 likely: returns low 28 bits */
s32 Sdy_GetIdNumber(s32 arg0) {
    return arg0 & 0x0FFFFFFF;
}
