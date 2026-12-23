/* game/menu/title_opening_task.c  0x800EDB98-0x800EDCB0. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

void *CLwTask_dtor(void *arg0, s32 arg1);
s32 COpeningTask_Init(void *arg0);
s32 COpeningTask_dtor(s32 arg0, s32 arg1);
M2C_UNK COpening_Load();
s32 COpening_ctor();
void __dl__FPv(s32 arg0);
s32 operator_new(M2C_UNK, M2C_UNK);

/* 800EDB98 size 0x44 proven: writes RTTI vtable of COpeningTask */
void *CLwTask_ctor(void *self, s32 priority);
extern void *__vt__COpeningTask[];

typedef struct COpeningTask {
    /* 0x0 */ u8 unk0_[0x10];
    /* 0x10 */ void **vtable;
    /* 0x14 */ u8 unk14_[0x4];
    /* 0x18 */ s8 step;
} COpeningTask;

/* Constructor of the task that plays the opening demo. The demo object itself is made later. */
void *COpeningTask_ctor(COpeningTask *self, s32 priority) {
    CLwTask_ctor(self, priority);
    self->step = 0;
    self->vtable = __vt__COpeningTask;
    return self;
}

/* 800EDBDC size 0x58 proven: vtable slot +08 of RTTI class COpeningTask */
s32 COpeningTask_dtor(s32 arg0, s32 arg1) {
    if (arg0 != 0) {
        CLwTask_dtor((void *) arg0, 0);
        if (arg1 > 0) {
            __dl__FPv(arg0);
        }
    }
    return arg0;
}

/* 800EDC34 size 0x4C proven: vtable slot +30 of RTTI class COpeningTask */
s32 COpeningTask_Init(void *arg0) {
    s32 var_r3;

    var_r3 = operator_new(0x1C6C, 0);
    if (var_r3 != 0) {
        var_r3 = COpening_ctor();
    }
    M2C_FIELD(arg0, s32 *, 0x14) = var_r3;
    COpening_Load();
    return 0;
}

/* 800EDC80 size 0x30 proven: vtable slot +34 of RTTI class COpeningTask */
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


/* Loading step of the opening task: nothing to wait for here (the demo loads its files itself), so it goes to
 * the running step at once (call f1C). */
s32 COpeningTask_WaitLoad(void *self) {
    ((Obj10 *) self)->f1C();
    return 0;
}
}
#pragma cplusplus reset
