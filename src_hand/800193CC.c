#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
void FileManager_RemoveRequest(FileManager *self, s32 id);
void operator_delete_array(void *p);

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

/* Gives up a file: cancels the request if it is still waiting, and lowers the use count of the loaded entry.
 * The data is freed when nobody uses it any more. */
void FileManager_Release(FileManager *self, s32 requestId, s32 entryId) {
    FileEntry *entry;

    FileManager_RemoveRequest(self, requestId);
    if (entryId != -1) {
        entry = FileManager_GetEntry(self, entryId);
        if (entry != NULL) {
            if (--entry->refCount == 0) {
                /* Do not free a buffer that belongs to the caller. */
                if (entry->ownsData && entry->data != NULL) {
                    operator_delete_array(entry->data);
                    entry->data = NULL;
                }
                entry->id = -1;
                entry->path[0] = 0;
                entry->data = NULL;
                entry->size = -1;
                entry->refCount = -1;
                entry->ownsData = 1;
                self->entryCount--;
            }
        }
    }
}
