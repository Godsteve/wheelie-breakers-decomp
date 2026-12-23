/* game/menu/cardshop_card_shop_task__800CB980.c: CCardShopTask_WaitLoad. Belongs to game/menu/cardshop_card_shop_task.c, kept apart because its declarations differ from its neighbours'. */
/* 800CB980 size 0x50 proven: vtable slot +34 of RTTI class CCardShopTask */
#include "wb/menu.h"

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

class CCardShopTask : public LwTask {
public:
    LwTask *child;
    CCardShop *cardShop;
};

extern "C" {
u32 CCardShop_WaitLoad(CCardShop *self);

/* Loading step of the card shop task: starts the main step as soon as the shop is ready. Always returns 0. */
s32 CCardShopTask_WaitLoad(CCardShopTask *self) {
    if (CCardShop_WaitLoad(self->cardShop) == 1) {
        self->startExec();
    }
    return 0;
}
}

#pragma cplusplus reset
