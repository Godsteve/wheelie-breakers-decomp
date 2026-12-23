/* Tells whether any file is still waiting to be freed. */
s32 CFileDeleteTask_IsBusy(CFileDeleteTask *self) {
    s32 isBusy = 0;
    s32 i;

    for (i = 0; i < 20; i++) {
        if ((s32)self->files[i] != 0) {
            isBusy = 1;
            break;
        }
    }
    return isBusy;
}
