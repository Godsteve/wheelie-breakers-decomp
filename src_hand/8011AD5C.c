/* Frees every waiting file whose loading has finished, together with its buffer. A file must not be freed
 * earlier, because the disc drive may still be writing into the buffer. */
s32 CFileDeleteTask_Exec(CFileDeleteTask *self) {
    s32 i;

    for (i = 0; i < 20; i++) {
        if ((s32)self->files[i] != 0 && File_IsLoaded(self->files[i])) {
            if ((s32)self->files[i] != 0) {
                File_dtor(self->files[i], 1);
                self->files[i] = NULL;
            }
            /* the buffer is optional */
            if ((s32)self->buffers[i] != 0) {
                if ((s32)self->buffers[i] != 0) {
                    operator_delete_array(self->buffers[i]);
                    self->buffers[i] = NULL;
                }
            }
        }
    }
    return 0;
}
