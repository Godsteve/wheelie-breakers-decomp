/* game/menu/system_init_task_part2.c  0x800EAFAC-0x800EAFCC. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

s32 CInitTask_Draw(void);
s32 CInitTask_Exec(void);
s32 CInitTask_ExecChild(void);
s32 CInitTask_ExecPause(void);

/* 800EAFAC size 0x8 proven: vtable slot +44 of RTTI class CInitTask */
s32 CInitTask_Exec(void) {
    return 0;
}

/* 800EAFB4 size 0x8 proven: vtable slot +48 of RTTI class CInitTask */
s32 CInitTask_ExecPause(void) {
    return 0;
}

/* 800EAFBC size 0x8 proven: vtable slot +68 of RTTI class CInitTask */
s32 CInitTask_Draw(void) {
    return 0;
}

/* 800EAFC4 size 0x8 proven: vtable slot +70 of RTTI class CInitTask */
s32 CInitTask_ExecChild(void) {
    return 0;
}
