u8 File_IsLoaded(void *file);

/* Waits for the two common files; when both are loaded the state becomes 2 (ready). */
void ScriptResource_Update(ScriptResource *self) {
    if (self->state == 1) {
        s32 loaded = 0;

        loaded += File_IsLoaded(self->commonFileA);
        loaded += File_IsLoaded(self->commonFileB);
        if ((u8)loaded == self->loadCount) {
            self->state = 2;
        }
    }
}
