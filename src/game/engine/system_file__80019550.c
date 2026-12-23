/* game/engine/system_file__80019550.c: FileManager_FindEntry. Belongs to game/engine/system_file.c, kept apart because its declarations differ from its neighbours'. */
/* 80019550 size 0x1E4 proven: searches entries by request id or path */
#include "wb/engine.h"

#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
s32 strcmp(const char *a, const char *b);

static inline s32 FileManager_FindPending(FileManager *self, s32 requestId) {
    s32 found = -1;
    s32 i;

    for (i = 0; i < 512; i++) {
        if (requestId == self->requests[i].id) {
            found = self->requests[i].id;
            break;
        }
    }
    return found;
}

static inline s32 FileManager_FindEntryByRequest(FileManager *self, s32 requestId) {
    s32 i;

    for (i = 0; i < 640; i++) {
        FileEntry *entry = &self->entries[i];
        s32 id = entry->id;
        if (id != -1 && entry->requestId == requestId) {
            return id;
        }
    }
    return -1;
}

static inline s32 FileManager_FindEntryByPath(FileManager *self, const char *path) {
    s32 i;

    for (i = 0; i < 640; i++) {
        FileEntry *entry = &self->entries[i];
        s32 id = entry->id;
        if (id != -1 && strcmp(entry->path, path) == 0) {
            return id;
        }
    }
    return -1;
}

/* Looks for the loaded entry of a request, by request id or by path. Returns -1 while the request is still
 * waiting. */
s32 FileManager_FindEntry(FileManager *self, s32 requestId, const char *path, s32 byRequestId) {
    s32 id;

    if (FileManager_FindPending(self, requestId) != -1) {
        return -1;
    }
    if (byRequestId) {
        id = FileManager_FindEntryByRequest(self, requestId);
    } else {
        id = FileManager_FindEntryByPath(self, path);
    }
    return id;
}
