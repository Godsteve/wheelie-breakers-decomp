void *File_GetData(void *file);

/* Returns the loaded file of a hologram background, or NULL. */
void *ScriptResource_GetBgSolidData(ScriptResource *self, u8 id) {
    if (id >= 14) {
        return NULL;
    }
    if (self->bgSolidFiles[id] != NULL) {
        return File_GetData(self->bgSolidFiles[id]);
    }
    return NULL;
}
