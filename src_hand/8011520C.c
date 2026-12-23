extern void *__vt__CPlayerEditTask[];
void *CPlayerEditMenu_dtor(void *self, s32 mode);

/* Destructor of the "Character Design" task: deletes its menu, then the CLwTask base. Frees the memory too if
 * mode is above 0. */
MenuTask *CPlayerEditTask_dtor(MenuTask *self, s32 mode) {
    if (self != NULL) {
        self->base.vtable = __vt__CPlayerEditTask;
        if (self->menu != NULL) {
            CPlayerEditMenu_dtor(self->menu, 1);
            self->menu = NULL;
        }
        CLwTask_dtor(&self->base, 0);
        if (mode > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}
