extern char lbl_8025B390[];
void *File_ctorPriority(void *self, const char *path, u8 type, s8 priority);
void *operator_new(u32 size, s32 heap);

/* Starts loading the file with the "Now Loading" picture. The picture stays hidden for now. Always returns 0. */
s32 CNowLoadingTask_Init(CNowLoadingTask *self) {
    void *file = operator_new(0x10C, 1);
    if (file != NULL) {
        file = File_ctorPriority(file, lbl_8025B390, 1, 1);
    }
    self->file = file;
    self->visible = 0;
    return 0;
}
