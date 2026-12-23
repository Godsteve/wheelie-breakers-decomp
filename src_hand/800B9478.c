extern s32 CStoryTask_vtable[];
void StoryCtrl_dtor(void *self, s32 flag);
void CStoryCharFile_dtor(void *self, s32 flag);
void *CLwTask_dtor(void *self, s16 flag);
void __dl__FPv(void *ptr);

/* Destructor of the story menu task. Frees the controller and the character files; the memory of the task is
 * freed only when flag is above 0. */
CStoryTask *CStoryTask_dtor(CStoryTask *self, s32 flag) {
    if (self != NULL) {
        self->base.vtable = CStoryTask_vtable;
        if (self->ctrl != NULL) {
            StoryCtrl_dtor(self->ctrl, 1);
            self->ctrl = NULL;
        }
        if (self->loader != NULL) {
            CStoryCharFile_dtor(self->loader, 1);
            self->loader = NULL;
        }
        CLwTask_dtor(self, 0);
        if (flag > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}
