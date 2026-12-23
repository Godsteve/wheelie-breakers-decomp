void *CWarningLogoView_dtor(void *self, s32 mode);

/* Frees the warning picture screen and its view. The object itself is freed only when mode is above 0. */
MenuObject *CWarningLogo_dtor(MenuObject *self, s32 mode) {
    s32 i;

    if (self != NULL) {
        /* there is only one view */
        for (i = 0; i < 1; i++) {
            if (self->view != NULL) {
                CWarningLogoView_dtor(self->view, 1);
                self->view = NULL;
            }
        }
        if (mode > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}
