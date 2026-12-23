/* game/menu/tune_test_riding_task_part2.c  0x800DF4C0-0x800DF50C. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

s32 CTestRidingTask_Init(void *arg0);
void CTestRiding_Load(void *arg0);
void *CTestRiding_ctor(void *arg0);
s32 operator_new(s32 arg0, s32 arg1);

/* 800DF4C0 size 0x4C proven: vtable slot +30 of RTTI class CTestRidingTask */
s32 CTestRidingTask_Init(void *arg0) {
    s32 var_r3;

    var_r3 = operator_new(0x68, 1);
    if (var_r3 != 0) {
        var_r3 = CTestRiding_ctor((void *) var_r3);
    }
    M2C_FIELD(arg0, s32 *, 0x20) = var_r3;
    CTestRiding_Load((void *) var_r3);
    return 0;
}
