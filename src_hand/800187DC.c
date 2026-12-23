extern FileManager *g_fileManager;
char *strcpy(char *dst, char *src);
s32 FileManager_Request(FileManager *self, char *path, void *buffer, s8 priority, u8 useMEM2, u8 option106, u8 compressed);

/* Opens a file and chooses the memory (MEM1 or MEM2) and whether the file is compressed and has to be unpacked
 * while loading. */
File *File_ctorEx(File *self, char *path, u8 useMEM2, u8 compressed, s8 priority) {
    strcpy(self->path, path);
    self->requestId = -1;
    self->entryId = -1;
    self->byRequestId = 0;
    self->requestId = FileManager_Request(g_fileManager, self->path, NULL, priority, useMEM2, 0, compressed);
    return self;
}
