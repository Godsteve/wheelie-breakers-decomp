/* game/menu/tune_tune_proc_base.c  0x800C96B8-0x800C9708. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

void __dl__FPv(s32 arg0);
s32 dtor_800C96C8(s32 arg0, s32 arg1);

/* 800C96B8 size 0x10 proven: RTTI name of vtable lbl_8026F0B8 */
#pragma cplusplus on
class CTuneProcBase {
public:
    virtual s32 waitLoad();
    virtual s32 exec();
    virtual void draw();
    virtual void release();
};
extern "C" {
extern void *lbl_8026F0B8[];
}

/* Constructor of the base class of the tuning screens. It only sets the function table. */
extern "C" void *CTuneProcBase_ctor(void **self) {
    *self = lbl_8026F0B8;
    return self;
}
#pragma cplusplus reset

/* 800C96C8 size 0x40 proven: base dtor called from all derived dtors, frees when flag */
s32 dtor_800C96C8(s32 arg0, s32 arg1) {
    if ((arg0 != 0) && (arg1 > 0)) {
        __dl__FPv(arg0);
    }
    return arg0;
}
