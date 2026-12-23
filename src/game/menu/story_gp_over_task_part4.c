/* game/menu/story_gp_over_task_part4.c  0x800F45A4-0x800F45D4. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"


/* 800F45A4 size 0x30 proven: vtable slot +34 of RTTI class CGPOverTask */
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


/* Runs while the task waits for loading. It does not wait here: slot 1C (FinishLoading) lets the task go on at
 * once, because Exec does the waiting for the files itself. */
s32 CGPOverTask_WaitLoad(void *task) {
    /* slot 1C: FinishLoading */
    ((Obj10 *) task)->f1C();
    return 0;
}
}
#pragma cplusplus reset
