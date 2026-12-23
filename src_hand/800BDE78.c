extern s32 CStoryScriptTask_vtable[];
extern char lbl_802563E4[];
void *CLwTask_ctor(void *self, s32 priority);
int sprintf(char *buffer, const char *format, ...);

/* Constructor of the task that plays a story script. stage and mode choose the script. A line of text with both
 * numbers is put together, but it is not used. */
CStoryScriptTask *CStoryScriptTask_ctor(CStoryScriptTask *self, s32 priority, s32 stage, s32 mode) {
    char path[128];

    CLwTask_ctor(self, priority);
    self->base.vtable = CStoryScriptTask_vtable;
    self->stage = stage;
    self->mode = mode;
    sprintf(path, lbl_802563E4, stage, mode);
    return self;
}
