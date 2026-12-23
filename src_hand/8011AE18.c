/* Puts a file, and a buffer that may be NULL, in the first free place of the list. When all 20 places are
 * taken, the file is forgotten and never freed. */
void CFileDeleteTask_Add(CFileDeleteTask *self, void *file, void *buffer) {
    s32 i;

    for (i = 0; i < 20; i++) {
        if ((s32)self->files[i] == 0) {
            self->files[i] = file;
            self->buffers[i] = buffer;
            return;
        }
    }
}
