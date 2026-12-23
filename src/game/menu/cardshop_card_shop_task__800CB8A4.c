/* game/menu/cardshop_card_shop_task__800CB8A4.c: CCardShopTask_dtor. Belongs to game/menu/cardshop_card_shop_task.c, kept apart because its declarations differ from its neighbours'. */
/* 800CB8A4 size 0x88 proven: vtable slot +08 of RTTI class CCardShopTask */
#include "wb/menu.h"

typedef struct CCardShopTask {
    /* 0x00 */ CLwTask base;
    /* 0x14 */ CLwTask *child;
    /* 0x18 */ void *cardShop;
} CCardShopTask;

extern void *__vt__CCardShopTask[];
void CCardShop_dtor(void *self, s32 flag);
void *CLwTask_dtor(CLwTask *self, s16 flag);
void __dl__FPv(void *ptr);

/* Destructor of the card shop task. Frees the shop; the memory of the task is freed only when flag is above 0. */
CCardShopTask *CCardShopTask_dtor(CCardShopTask *self, s32 flag) {
    if (self != NULL) {
        self->base.vtable = __vt__CCardShopTask;
        if (self->cardShop != NULL) {
            CCardShop_dtor(self->cardShop, 1);
            self->cardShop = NULL;
        }
        CLwTask_dtor(&self->base, 0);
        if (flag > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}
