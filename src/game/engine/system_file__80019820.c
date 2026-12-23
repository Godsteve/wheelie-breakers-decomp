/* game/engine/system_file__80019820.c: FileManager_GetEntryStatus. Belongs to game/engine/system_file.c, kept apart because its declarations differ from its neighbours'. */
/* 80019820 size 0xE0 proven: 0 when the entry is ready, used by IsLoaded */
#include "wb/engine.h"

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

/* Returns 0 when the file is loaded and 1 when there is no entry for it yet. */
s32 FileManager_GetEntryStatus(FileManager *self, s32 id) {
    return FileManager_GetEntry(self, id) == NULL;
}
