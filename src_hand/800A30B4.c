void *File_GetData(void *file);

/* Returns the loaded file of a background, or NULL. */
void *ScriptResource_GetBgData(ScriptResource *self, u8 id) {
    if (id >= 14) {
        return NULL;
    }
    if (self->bgFiles[id] != NULL) {
        return File_GetData(self->bgFiles[id]);
    }
    return NULL;
}
