/* game/menu/story_prologue_task_part5.c  0x800D4FC8-0x800D5008. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

s32 CPrologueTask_Draw(void *arg0);
s32 CPrologueTask_ExecChild(void);
s32 CPrologueTask_ExecError(void);
s32 CPrologueTask_ExecPause(void);
void CPrologue_Draw(void *arg0);

/* 800D4FC8 size 0x8 proven: vtable slot +48 of RTTI class CPrologueTask */
s32 CPrologueTask_ExecPause(void) {
    return 0;
}

/* 800D4FD0 size 0x8 proven: vtable slot +4c of RTTI class CPrologueTask */
s32 CPrologueTask_ExecError(void) {
    return 0;
}

/* 800D4FD8 size 0x28 proven: vtable slot +68 of RTTI class CPrologueTask */
s32 CPrologueTask_Draw(void *arg0) {
    CPrologue_Draw(M2C_FIELD(arg0, void **, 0x18));
    return 0;
}

/* 800D5000 size 0x8 proven: vtable slot +70 of RTTI class CPrologueTask */
s32 CPrologueTask_ExecChild(void) {
    return 0;
}
