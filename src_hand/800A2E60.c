s32 File_IsLoaded(void *file);

/* Returns 1 when a file is loaded. kind: 0 character, 1 background, 2 hologram background. A hologram
 * background that does not exist also counts as loaded. */
u32 ScriptResource_IsLoaded(ScriptResource *self, u8 id, s32 kind) {
    switch (kind) {
    case 0:
        if (id < 22 && self->chrFiles[id] != NULL) {
            return File_IsLoaded(self->chrFiles[id]);
        }
        break;
    case 1:
        if (id < 14 && self->bgFiles[id] != NULL) {
            return File_IsLoaded(self->bgFiles[id]);
        }
        break;
    case 2:
        if (id < 14) {
            if (self->bgSolidFiles[id] != NULL) {
                return File_IsLoaded(self->bgSolidFiles[id]);
            }
            return 1;
        }
        break;
    }
    return 0;
}
