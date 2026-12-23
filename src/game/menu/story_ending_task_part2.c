/* game/menu/story_ending_task_part2.c  0x800E3FF0-0x800E4088. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

s32 CEndingTask_Init(void *arg0);
void *CStaffRoll_ctor(void *arg0);
s32 operator_new(s32 arg0, s32 arg1);

/* 800E3FF0 size 0x48 proven: vtable slot +30 of RTTI class CEndingTask */
s32 CEndingTask_Init(void *arg0) {
    s32 var_r3;

    var_r3 = operator_new(0x58, 1);
    if (var_r3 != 0) {
        var_r3 = CStaffRoll_ctor((void *) var_r3);
    }
    M2C_FIELD(arg0, s32 *, 0x14) = var_r3;
    return 0;
}

/* 800E4038 size 0x50 proven: vtable slot +34 of RTTI class CEndingTask */
#pragma cplusplus on
class Obj10 {
public:
    u8 data[0x10];
    virtual void f08();
    virtual void f0C();
    virtual void f10();
    virtual void f14();
    virtual void f18();
    virtual void f1C();
};
extern "C" {
s32 CStaffRoll_WaitLoad(void *self);

/* Loading step of the staff roll task: when the staff roll is ready, it starts the running step (call f1C). */
s32 CEndingTask_WaitLoad(void *self) {
    if (CStaffRoll_WaitLoad((void *) M2C_FIELD(self, void **, 0x14)) == 1U) {
        ((Obj10 *) self)->f1C();
    }
    return 0;
}
}
#pragma cplusplus reset
