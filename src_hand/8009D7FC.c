extern void *gSoundManager;

/* Destructor of the shared menu data. Deletes the two files and the menu frame and fades the menu music out
 * over 20 frames; with freeMemory above 0 the object itself too. */
void *MenuData_dtor(MenuData *self, s32 freeMemory) {
    MenuData *fileSlot;
    s32 fileNo;
    void *oldFile;
    void *oldFrame;

    if (self != NULL) {
        fileSlot = self;
        fileNo = 0;
        do {
            oldFile = fileSlot->file[0];
            if (oldFile != NULL) {
                File_dtor(oldFile, 1);
                fileSlot->file[0] = NULL;
            }
            fileNo += 1;
            fileSlot = (MenuData *)((s8 *)fileSlot + 4);
        } while (fileNo < 2);
        oldFrame = self->frame;
        if (oldFrame != NULL) {
            MenuBaseView_dtor(oldFrame, 1);
            self->frame = NULL;
        }
        SoundManager_Stop(gSoundManager, (u32 *) &self->bgmHandle, 0x14);
        self->bgmHandle = 0;
        if (freeMemory > 0) {
            __dl__FPv((s32) self);
        }
    }
    return self;
}
