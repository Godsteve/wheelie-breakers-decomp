extern void *__vt__CWarningLogoTask[];
void *CWarningLogo_dtor(void *self, s32 mode);
void *CWarningLogoFile_dtor(void *self, s32 mode);

/* Frees the warning task with its picture and its file. The task itself is freed only when mode is above 0. */
MenuTask *CWarningLogoTask_dtor(MenuTask *self, s32 mode) {
    if (self != NULL) {
        self->base.vtable = __vt__CWarningLogoTask;
        if (self->menu != NULL) {
            CWarningLogo_dtor(self->menu, 1);
            self->menu = NULL;
        }
        if (self->menuCommon != NULL) {
            CWarningLogoFile_dtor(self->menuCommon, 1);
            self->menuCommon = NULL;
        }
        CLwTask_dtor(&self->base, 0);
        if (mode > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}
