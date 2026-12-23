typedef struct CDekkiTuneTask {
    /* 0x00 */ CLwTask base;
    /* 0x14 */ CLwTask *child;
    /* 0x18 */ void *menu;
} CDekkiTuneTask;

extern void *__vt__CDekkiTuneTask[];
void *CDekkiTuneMenu_dtor(void *self, s32 flag);
void *CLwTask_dtor(CLwTask *self, s16 flag);
void __dl__FPv(void *ptr);

/* Destructor of the deck tuning task: deletes the menu. flag > 0 also frees the object itself. */
CDekkiTuneTask *CDekkiTuneTask_dtor(CDekkiTuneTask *self, s32 flag) {
    if (self != NULL) {
        self->base.vtable = __vt__CDekkiTuneTask;
        if (self->menu != NULL) {
            CDekkiTuneMenu_dtor(self->menu, 1);
            self->menu = NULL;
        }
        CLwTask_dtor(&self->base, 0);
        if (flag > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}
