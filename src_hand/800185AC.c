extern FileManager *g_fileManager;
char *strcpy(char *dst, char *src);
s32 FileManager_Request(FileManager *self, char *path, void *buffer, s8 priority, u8 useMEM2, u8 byRequestId, u8 compressed);

/* Opens a file: stores the path and puts a load request into the queue. The data arrives later; entryId stays
 * -1 until then. */
File *File_ctor(File *self, char *path, s8 priority) {
    strcpy(self->path, path);
    self->requestId = -1;
    self->entryId = -1;
    self->byRequestId = 0;
    self->requestId = FileManager_Request(g_fileManager, self->path, NULL, priority, 0, 0, 0);
    return self;
}
