/* game/menu/cardshop_card_shop_task.c  0x800CB860-0x800CB8A4. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"


/* 800CB860 size 0x44 proven: writes RTTI vtable of CCardShopTask */
typedef struct CCardShopTask {
    /* 0x00 */ CLwTask base;
    /* 0x14 */ CLwTask *child;
    /* 0x18 */ void *cardShop;
} CCardShopTask;

extern void *__vt__CCardShopTask[];
void *CLwTask_ctor(CLwTask *self, s32 priority);

/* Constructor of the card shop task. The shop itself is created later. */
CCardShopTask *CCardShopTask_ctor(CCardShopTask *self, s32 priority) {
    CLwTask_ctor(&self->base, priority);
    self->base.vtable = __vt__CCardShopTask;
    self->cardShop = NULL;
    return self;
}
