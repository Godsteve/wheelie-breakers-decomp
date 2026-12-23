extern void *__vt__CStoryNextTask[];
void *CStoryNextMenu_dtor(void *self, s32 mode);

/* Frees the "next stage" task and its menu. The task itself is freed only when mode is above 0. */
MenuTask *CStoryNextTask_dtor(MenuTask *self, s32 mode) {
    if (self != NULL) {
        self->base.vtable = __vt__CStoryNextTask;
        if (self->menu != NULL) {
            CStoryNextMenu_dtor(self->menu, 1);
            self->menu = NULL;
        }
        CLwTask_dtor(&self->base, 0);
        if (mode > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}
