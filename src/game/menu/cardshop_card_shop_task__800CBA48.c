/* game/menu/cardshop_card_shop_task__800CBA48.c: CCardShopTask_ExecChild. Belongs to game/menu/cardshop_card_shop_task.c, kept apart because its declarations differ from its neighbours'. */
/* 800CBA48 size 0x98 proven: vtable slot +70 of RTTI class CCardShopTask */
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
    virtual void resume();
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
    LwTask *unk14;
    void *cardShop;
    LwTask *child;
};

extern "C" {
void CCardShop_Draw(void *self);

/* Runs while a child task of the card shop is active. When it has ended it is deleted, the shop goes on and is
 * drawn at once. Always returns 0. */
s32 CCardShopTask_ExecChild(CCardShopTask *self) {
    if (self->child->isEnded()) {
        if (self->child != NULL) {
            delete self->child;
            self->child = NULL;
        }
        self->resume();
        if (self->cardShop != NULL) {
            CCardShop_Draw(self->cardShop);
        }
    }
    return 0;
}
}

#pragma cplusplus reset
