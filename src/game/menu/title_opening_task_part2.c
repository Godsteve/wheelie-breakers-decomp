/* game/menu/title_opening_task_part2.c  0x800EDD4C-0x800EDDEC. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

s32 COpeningTask_Draw(void *arg0);
s32 COpeningTask_DrawMid(void *arg0);
s32 COpeningTask_DrawPre(void *arg0);
s32 COpeningTask_DrawPrePause(void);
s32 COpeningTask_ExecChild(void);
s32 COpeningTask_ExecError(void);
s32 COpeningTask_ExecPause(void);
void COpening_Draw(void *arg0);
void COpening_DrawEffects(void *arg0);
void COpening_DrawPre(void *arg0);

/* 800EDD4C size 0x8 proven: vtable slot +48 of RTTI class COpeningTask */
s32 COpeningTask_ExecPause(void) {
    return 0;
}

/* 800EDD54 size 0x8 proven: vtable slot +4c of RTTI class COpeningTask */
s32 COpeningTask_ExecError(void) {
    return 0;
}

/* 800EDD5C size 0x30 proven: vtable slot +50 of RTTI class COpeningTask */
s32 COpeningTask_DrawPre(void *arg0) {
    void *temp_r3;

    temp_r3 = M2C_FIELD(arg0, void **, 0x14);
    if (temp_r3 != NULL) {
        COpening_DrawPre(temp_r3);
    }
    return 0;
}

/* 800EDD8C size 0x8 proven: vtable slot +54 of RTTI class COpeningTask */
s32 COpeningTask_DrawPrePause(void) {
    return 0;
}

/* 800EDD94 size 0x28 proven: vtable slot +68 of RTTI class COpeningTask */
s32 COpeningTask_Draw(void *arg0) {
    COpening_Draw(M2C_FIELD(arg0, void **, 0x14));
    return 0;
}

/* 800EDDBC size 0x28 proven: vtable slot +6c of RTTI class COpeningTask */
s32 COpeningTask_DrawMid(void *arg0) {
    COpening_DrawEffects(M2C_FIELD(arg0, void **, 0x14));
    return 0;
}

/* 800EDDE4 size 0x8 proven: vtable slot +70 of RTTI class COpeningTask */
s32 COpeningTask_ExecChild(void) {
    return 0;
}
