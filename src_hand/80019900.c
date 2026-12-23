#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
static inline FileEntry *FileManager_GetEntry(FileManager *self, s32 id) {
    s32 i;

    if (id == -1) {
        return NULL;
    }
    for (i = 0; i < 640; i++) {
        FileEntry *entry = &self->entries[i];
        if (entry->id == id) {
            return entry;
        }
    }
    return NULL;
}

/* Returns the data of a loaded file, or NULL if there is no such entry. */
void *FileManager_GetEntryData(FileManager *self, s32 id) {
    void *data = NULL;
    FileEntry *entry = FileManager_GetEntry(self, id);

    if (entry != NULL) {
        data = entry->data;
    }
    return data;
}
