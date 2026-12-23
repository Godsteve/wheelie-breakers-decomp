extern s32 CStoryTitleTask_vtable[];
void StoryTitleCtrl_dtor(void *self, s32 flag);
void *CLwTask_dtor(void *self, s16 flag);
void __dl__FPv(void *ptr);

/* Destructor of the stage title task. Frees the controller; the memory of the task is freed only when flag is
 * above 0. */
MenuTask *CStoryTitleTask_dtor(MenuTask *self, s32 flag) {
    if (self != NULL) {
        self->base.vtable = CStoryTitleTask_vtable;
        if (self->ctrl != NULL) {
            StoryTitleCtrl_dtor(self->ctrl, 1);
            self->ctrl = NULL;
        }
        CLwTask_dtor(self, 0);
        if (flag > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}
