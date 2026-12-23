/* game/menu/save_load_task_part2.c  0x80119E50-0x80119E68. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

s32 CLoadTask_Draw(void);
s32 CLoadTask_ExecError(void);
s32 CLoadTask_ExecPause(void);

/* 80119E50 size 0x8 proven: vtable slot +48 of RTTI class CLoadTask */
s32 CLoadTask_ExecPause(void) {
    return 0;
}

/* 80119E58 size 0x8 proven: vtable slot +4c of RTTI class CLoadTask */
s32 CLoadTask_ExecError(void) {
    return 0;
}

/* 80119E60 size 0x8 proven: vtable slot +68 of RTTI class CLoadTask */
s32 CLoadTask_Draw(void) {
    return 0;
}
