extern s32 CTutorialMenuTask_vtable[];
void TutorialMenuCtrl_dtor(void *self, s32 flag);
void *CLwTask_dtor(void *self, s16 flag);
void __dl__FPv(void *ptr);

/* Destructor of the tutorial menu task. Frees the controller; the memory of the task is freed only when flag is
 * above 0. */
MenuTask *CTutorialMenuTask_dtor(MenuTask *self, s32 flag) {
    if (self != NULL) {
        self->base.vtable = CTutorialMenuTask_vtable;
        if (self->ctrl != NULL) {
            TutorialMenuCtrl_dtor(self->ctrl, 1);
            self->ctrl = NULL;
        }
        CLwTask_dtor(self, 0);
        if (flag > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}
