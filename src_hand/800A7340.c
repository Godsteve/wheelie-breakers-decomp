extern s32 CProfileSelectTask_vtable[];
void ProfileSelectCtrl_dtor(void *self, s32 flag);
void *CLwTask_dtor(void *self, s16 flag);
void __dl__FPv(void *ptr);

/* Destructor of the profile choice task. Deletes the page; with flag above 0 the object itself too. */
MenuTask *CProfileSelectTask_dtor(MenuTask *self, s32 flag) {
    if (self != NULL) {
        self->base.vtable = CProfileSelectTask_vtable;
        if (self->ctrl != NULL) {
            ProfileSelectCtrl_dtor(self->ctrl, 1);
            self->ctrl = NULL;
        }
        CLwTask_dtor(self, 0);
        if (flag > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}
