extern s32 CProfileDataTask_vtable[];
void ProfileDataCtrl_dtor(void *self, s32 flag);
void *CLwTask_dtor(void *self, s16 flag);
void __dl__FPv(void *ptr);

/* Destructor of the profile list task. Frees the controller first; the memory of the task is freed only when
 * flag is above 0. */
CProfileDataTask *CProfileDataTask_dtor(CProfileDataTask *self, s32 flag) {
    if (self != NULL) {
        self->base.vtable = CProfileDataTask_vtable;
        if (self->ctrl != NULL) {
            ProfileDataCtrl_dtor(self->ctrl, 1);
            self->ctrl = NULL;
        }
        CLwTask_dtor(self, 0);
        if (flag > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}
