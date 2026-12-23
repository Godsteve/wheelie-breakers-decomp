extern FileManager *g_fileManager;
char *strcpy(char *dst, char *src);
s32 FileManager_Request(FileManager *self, char *path, void *buffer, s8 priority, u8 useMEM2, u8 byRequestId, u8 compressed);

/* Opens a file and loads it into a buffer given by the caller. Flag 2 makes a separate entry that is found by
 * its request id. */
File *File_ctorBuffer(File *self, char *path, u32 flags, void *buffer, s8 priority) {
    s32 byRequestId = 0;

    if (flags & 2) {
        byRequestId = 1;
    }
    strcpy(self->path, path);
    self->byRequestId = byRequestId;
    self->requestId = -1;
    self->entryId = -1;
    self->requestId = FileManager_Request(g_fileManager, self->path, buffer, priority, 0, byRequestId, 0);
    return self;
}
