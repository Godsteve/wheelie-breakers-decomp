/* game/race2/graphics_anm_blend_part2.c  0x80084E00-0x80084E54. File name and borders are suggestions; see docs/regions/race2.md. */
#include "wb/race2.h"

s32 AnmBlend_GetObj(AnmBlend *self);

/* 80084E00 size 0x54 proven: returns the blend AnmObj by kind */
s32 AnmBlend_GetObj(AnmBlend *self) {
    s32 temp_r0;
    void *var_r4;

    temp_r0 = self->kind;
    var_r4 = NULL;
    switch (temp_r0) {                              /* irregular */
    case 0:
        var_r4 = self->chr;
        break;
    case 2:
        var_r4 = self->texpat;
        break;
    case 3:
        var_r4 = self->texsrt;
        break;
    case 4:
        var_r4 = self->vis;
        break;
    }
    return (s32) var_r4;
}
