extern FileManager *g_fileManager;
char *strcpy(char *dst, char *src);
s32 FileManager_Request(FileManager *self, char *path, void *buffer, s8 priority, u8 toMEM2, u8 byRequestId, u8 compressed);

/* Opens a file with option flags: 1 = load into MEM2, 2 = keep a separate entry that is found by its request id
 * and not by its path. */
File *File_ctorFlags(File *self, char *path, u32 flags, s8 priority) {
    s32 useMEM2 = 0;
    s32 byRequestId;

    if (flags & 1) {
        useMEM2 = 1;
    }
    byRequestId = 0;
    if (flags & 2) {
        byRequestId = 1;
    }
    strcpy(self->path, path);
    self->byRequestId = byRequestId;
    self->requestId = -1;
    self->entryId = -1;
    self->requestId = FileManager_Request(g_fileManager, self->path, NULL, priority, useMEM2, byRequestId, 0);
    return self;
}
