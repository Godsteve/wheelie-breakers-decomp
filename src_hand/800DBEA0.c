typedef struct CDestinyDrawTask {
    /* 0x00 */ CLwTask base;
    /* 0x14 */ CLwTask *child;
    /* 0x18 */ void *destinyDraw;
} CDestinyDrawTask;

extern void *__vt__CDestinyDrawTask[];
void CDestinyDraw_dtor(void *self, s32 flag);
void *CLwTask_dtor(CLwTask *self, s16 flag);
void __dl__FPv(void *ptr);

/* Destructor of the Destiny Draw task: deletes the screen object. flag > 0 also frees the object itself. */
CDestinyDrawTask *CDestinyDrawTask_dtor(CDestinyDrawTask *self, s32 flag) {
    if (self != NULL) {
        self->base.vtable = __vt__CDestinyDrawTask;
        if (self->destinyDraw != NULL) {
            CDestinyDraw_dtor(self->destinyDraw, 1);
            self->destinyDraw = NULL;
        }
        CLwTask_dtor(&self->base, 0);
        if (flag > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}
