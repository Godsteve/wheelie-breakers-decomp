/* game/menu/tune_dwhell_tune_task_part2.c  0x800DCEF4-0x800DCF6C. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

s32 **CDwhellTuneMenu_ctor(s32 **arg0);
s32 CDwhellTuneTask_Init(void *arg0);
s32 operator_new(s32 arg0, s32 arg1);

/* 800DCEF4 size 0x48 proven: vtable slot +30 of RTTI class CDwhellTuneTask */
s32 CDwhellTuneTask_Init(void *arg0) {
    s32 var_r3;

    var_r3 = operator_new(0x74, 1);
    if (var_r3 != 0) {
        var_r3 = CDwhellTuneMenu_ctor((s32 **) var_r3);
    }
    M2C_FIELD(arg0, s32 *, 0x18) = var_r3;
    return 0;
}

/* 800DCF3C size 0x30 proven: vtable slot +34 of RTTI class CDwhellTuneTask */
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

/* Loading step of the Duel Runner tuning task: nothing to wait for here (the menu loads its files itself), so
 * the running step starts at once. */
extern "C" s32 CDwhellTuneTask_WaitLoad(LwTask *self) {
    self->startExec();
    return 0;
}

#pragma cplusplus reset
