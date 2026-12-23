/* game/menu/tune_test_riding_task_part3.c  0x800DF664-0x800DF68C. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

s32 CTestRidingTask_Draw(void *arg0);
void CTestRiding_Draw(void *arg0);

/* 800DF664 size 0x28 proven: vtable slot +68 of RTTI class CTestRidingTask */
s32 CTestRidingTask_Draw(void *arg0) {
    CTestRiding_Draw(M2C_FIELD(arg0, void **, 0x20));
    return 0;
}
