void *File_GetData(void *file);

/* Returns the loaded file of a character, or NULL. */
void *ScriptResource_GetChrData(ScriptResource *self, u8 id) {
    if (id >= 22) {
        return NULL;
    }
    if (self->chrFiles[id] != NULL) {
        return File_GetData(self->chrFiles[id]);
    }
    return NULL;
}
