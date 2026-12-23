/* game/engine/system_file__8001933C.c: FileManager_AddArchive. Belongs to game/engine/system_file.c, kept apart because its declarations differ from its neighbours'. */
/* 8001933C size 0x78 proven: ARCInitHandle on a loaded archive */
#include "wb/engine.h"

typedef struct ARCHandle { u8 unk0[0x1C]; } ARCHandle;
typedef struct ArchiveManager {
    u8 unk0[0x4F580];
    s32 archiveCount;        /* 0x4F580 */
    void *archiveData[20];   /* 0x4F584 */
    ARCHandle archives[20];  /* 0x4F5D4 */
} ArchiveManager;

s32 ARCInitHandle(void *data, ARCHandle *handle);

/* Adds a loaded archive to the list, at most 20. Returns 1 on success and 0 when the list is full. */
s32 FileManager_AddArchive(ArchiveManager *self, void *data) {
    if (self->archiveCount >= 20) {
        return 0;
    }
    self->archiveData[self->archiveCount] = data;
    ARCInitHandle(data, &self->archives[self->archiveCount]);
    self->archiveCount++;
    return 1;
}
