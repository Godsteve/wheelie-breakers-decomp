typedef struct CEndingTask {
    /* 0x00 */ CLwTask base;
    /* 0x14 */ void *staffRoll;
} CEndingTask;

extern void *__vt__CEndingTask[];
void *CStaffRoll_dtor(void *self, s32 flag);
void *CLwTask_dtor(CLwTask *self, s16 flag);
void __dl__FPv(void *ptr);

/* Destructor of the staff roll task: deletes the staff roll. flag > 0 also frees the object itself. */
CEndingTask *CEndingTask_dtor(CEndingTask *self, s32 flag) {
    if (self != NULL) {
        self->base.vtable = __vt__CEndingTask;
        if (self->staffRoll != NULL) {
            CStaffRoll_dtor(self->staffRoll, 1);
            self->staffRoll = NULL;
        }
        CLwTask_dtor(&self->base, 0);
        if (flag > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}
