extern s32 CStoryScriptTask_vtable[];
extern char lbl_802563E4[];
s32 DVDChangeDir(const char *dir);
void *CLwTask_dtor(void *self, s16 flag);
void __dl__FPv(void *ptr);

/* Destructor of the story script task. Sets the current folder of the disc back to the root; the memory of the
 * task is freed only when flag is above 0. */
CStoryScriptTask *CStoryScriptTask_dtor(CStoryScriptTask *self, s32 flag) {
    if (self != NULL) {
        self->base.vtable = CStoryScriptTask_vtable;
        DVDChangeDir(lbl_802563E4 + 0x14);
        CLwTask_dtor(self, 0);
        if (flag > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}
