/* game/menu/tune_dekki_tune_task_part2.c  0x800D7A98-0x800D7B18. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

s32 **CDekkiTuneMenu_ctor(s32 **arg0);
s32 CDekkiTuneTask_Init(void *arg0);
s32 operator_new(s32 arg0, s32 arg1);

/* 800D7A98 size 0x50 proven: vtable slot +30 of RTTI class CDekkiTuneTask */
s32 CDekkiTuneTask_Init(void *arg0) {
    s32 var_r3;

    var_r3 = operator_new(0x58, 1);
    if (var_r3 != 0) {
        var_r3 = CDekkiTuneMenu_ctor((s32 **) var_r3);
    }
    M2C_FIELD(arg0, s32 *, 0x18) = var_r3;
    M2C_FIELD(arg0, s32 *, 0x1C) = 0;
    return 0;
}

/* 800D7AE8 size 0x30 proven: vtable slot +34 of RTTI class CDekkiTuneTask */
#pragma cplusplus on

class LwTask {
public:
    s32 state;
    s32 priority;
    LwTask *next;
    LwTask *prev;
    virtual ~LwTask();
    virtual void unk0C();
    virtual void unk10();
    virtual void startChild();
    virtual void unk18();
    virtual void startExec();
    virtual void unk20();
    virtual void unk24();
    virtual void end();
    virtual s32 isEnded();
};

/* Loading step of the deck tuning task: nothing to wait for here (the menu loads its files itself), so the
 * running step starts at once. */
extern "C" s32 CDekkiTuneTask_WaitLoad(LwTask *self) {
    self->startExec();
    return 0;
}

#pragma cplusplus reset
