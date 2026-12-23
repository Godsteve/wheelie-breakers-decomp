/* game/engine/system_file__80019734.c: FileManager_GetEntrySize. Belongs to game/engine/system_file.c, kept apart because its declarations differ from its neighbours'. */
/* 80019734 size 0xEC proven: entry field 10C */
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

/* Returns the size of a loaded file, or 0 if there is no such entry. */
s32 FileManager_GetEntrySize(FileManager *self, s32 id) {
    s32 size = 0;
    FileEntry *entry = FileManager_GetEntry(self, id);

    if (entry != NULL) {
        size = entry->size;
    }
    return size;
}
