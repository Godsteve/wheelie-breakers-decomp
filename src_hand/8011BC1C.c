extern void *__vt__CMatchUpTopTask[];
void *CMatchUpTopMenu_dtor(void *self, s32 mode);

/* Frees the match-up top task and its menu. The task itself is freed only when mode is above 0. */
MenuTask *CMatchUpTopTask_dtor(MenuTask *self, s32 mode) {
    if (self != NULL) {
        self->base.vtable = __vt__CMatchUpTopTask;
        if (self->menu != NULL) {
            CMatchUpTopMenu_dtor(self->menu, 1);
            self->menu = NULL;
        }
        CLwTask_dtor(&self->base, 0);
        if (mode > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}
