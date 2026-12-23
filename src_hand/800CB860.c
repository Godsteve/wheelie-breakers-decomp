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
