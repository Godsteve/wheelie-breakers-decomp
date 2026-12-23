extern void *__vt__CStoryClearTask[];

typedef struct CStoryClearTask {
    /* 0x0 */ u8 unk0_[0x10];
    /* 0x10 */ void **vtable;
    /* 0x14 */ u8 unk14_[0x8];
    /* 0x1C */ void *menu;
} CStoryClearTask;

/* Destructor of the task for the ending picture with Yusei after Story Mode: deletes its menu, then the CLwTask
 * base. Frees the memory too if destroy is above 0. */
void *CStoryClearTask_dtor(CStoryClearTask *self, s32 destroy) {
    if (self != NULL) {
        self->vtable = __vt__CStoryClearTask;
        if (self->menu != NULL) {
            CStoryClearMenu_dtor(self->menu, 1);
            self->menu = NULL;
        }
        CLwTask_dtor(self, 0);
        if (destroy > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}
