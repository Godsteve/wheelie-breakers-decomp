extern void *__vt__CKeybordDwhellTask[];
void *CKeybordDwhellMenu_dtor(void *self, s32 mode);

/* Frees the Duel Runner name task and its menu. The task itself is freed only when mode is above 0. */
MenuTask *CKeybordDwhellTask_dtor(MenuTask *self, s32 mode) {
    if (self != NULL) {
        self->base.vtable = __vt__CKeybordDwhellTask;
        if (self->menu != NULL) {
            CKeybordDwhellMenu_dtor(self->menu, 1);
            self->menu = NULL;
        }
        CLwTask_dtor(&self->base, 0);
        if (mode > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}
