char *strcpy(char *dst, char *src);

/* Stores a file that has been read in a free entry, with a new id and a use count of 1. */
void FileManager_AddEntry(FileManager *self, char *path, s32 size, void *data, s32 ownsData, s32 requestId) {
    FileEntry *entry = NULL;
    s32 i;
    s32 newId;

    self->entryCount++;
    for (i = 0; i < 640; i++) {
        if (self->entries[i].id == -1) {
            entry = &self->entries[i];
            break;
        }
    }
    /* Keep the running ids positive after an overflow. */
    if (self->nextEntryId < 0) {
        self->nextEntryId = 0;
    }
    newId = self->nextEntryId;
    self->nextEntryId = newId + 1;
    entry->id = newId;
    entry->requestId = requestId;
    strcpy(entry->path, path);
    entry->size = size;
    entry->refCount = 1;
    entry->data = data;
    entry->ownsData = ownsData;
}
