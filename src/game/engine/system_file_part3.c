/* game/engine/system_file_part3.c  0x800193B4-0x80019550. File name and borders are suggestions; see docs/regions/engine.md. */
#include "wb/engine.h"

s32 FileManager_AddRequest(FileManager *self, const char *path, void *buffer, s8 priority, u8 useMEM2, u8 option106, u8 compressed);
void FileManager_ClearArchives(FileManager *self);
s32 FileManager_Request(FileManager *self, const char *path, void *buffer, s8 priority, u8 useMEM2, u8 option106, u8 compressed);

/* 800193B4 size 0x10 proven: archive count = 0 */
void FileManager_ClearArchives(FileManager *self) {
    self->archiveCount = 0;
}

/* 800193C4 size 0x8 proven: tail call used by File constructors to queue a path */
/* Puts a file into the load queue and returns the request id. It only passes everything on to
 * FileManager_AddRequest; option106 is the "find by request id" setting of the File constructors. */
s32 FileManager_Request(FileManager *self, const char *path, void *buffer, s8 priority, u8 useMEM2, u8 option106, u8 compressed) {
    return FileManager_AddRequest(self, path, buffer, priority, useMEM2, option106, compressed);
}

/* 800193CC size 0x184 proven: drops a reference and frees the entry data */
#pragma push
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
#pragma pop
