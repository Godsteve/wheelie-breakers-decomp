s32 FileManager_AddRequest(FileManager *self, const char *path, void *buffer, s8 priority, u8 useMEM2, u8 option106, u8 compressed);

/* Puts a file into the load queue and returns the request id. It only passes everything on to
 * FileManager_AddRequest; option106 is the "find by request id" setting of the File constructors. */
s32 FileManager_Request(FileManager *self, const char *path, void *buffer, s8 priority, u8 useMEM2, u8 option106, u8 compressed) {
    return FileManager_AddRequest(self, path, buffer, priority, useMEM2, option106, compressed);
}
