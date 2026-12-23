extern void *__vt__CMatchUpTask[];

/* Destructor of the match-up task: frees all screens that are still open, then the CLwTask base. Frees the
 * memory too if destroy is above 0. */
void *CMatchUpTask_dtor(CMatchUpTask *self, s32 destroy) {
    if (self != NULL) {
        self->base.vtable = __vt__CMatchUpTask;
        CMatchUpTask_ReleaseScreens(self);
        CLwTask_dtor(self, 0);
        if (destroy > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}
