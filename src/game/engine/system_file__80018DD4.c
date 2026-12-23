/* game/engine/system_file__80018DD4.c: FileManager_Update. Belongs to game/engine/system_file.c, kept apart because its declarations differ from its neighbours'. */
/* 80018DD4 size 0x1A4 proven: switch on DVD drive status, finishes reads */
#include "wb/engine.h"

typedef struct DVDFileInfo {
    /* 0x00 */ u8 commandBlock[0x30];
    /* 0x30 */ u32 startAddr;
    /* 0x34 */ s32 length;
    /* 0x38 */ void *callback;
} DVDFileInfo;
typedef struct ARCHandle { u8 data[0x1C]; } ARCHandle;
typedef struct ARCFileInfo {
    /* 0x0 */ ARCHandle *handle;
    /* 0x4 */ u32 startOffset;
    /* 0x8 */ u32 length;
} ARCFileInfo;
typedef struct CXUncompContextLZ {
    /* 0x00 */ u8 *dest;
    /* 0x04 */ s32 bytesLeft;
    /* 0x08 */ s32 outputLimit;
    /* 0x0C */ s32 length;
    /* 0x10 */ u8 flags;
    /* 0x11 */ u8 flagBitsLeft;
    /* 0x12 */ u8 extendedLength;
    /* 0x13 */ u8 headerSize;
    /* 0x14 */ u8 unk14[4];
} CXUncompContextLZ;
typedef struct Request Request;
struct Request {
    /* 0x000 */ s32 id; /* -1 free */
    /* 0x004 */ char path[0x100];
    /* 0x104 */ s8 priority; /* smaller first */
    /* 0x105 */ u8 useMEM2;
    /* 0x106 */ u8 option106; /* skips the search for an already loaded entry */
    /* 0x108 */ Request *prev;
    /* 0x10C */ Request *next;
    /* 0x110 */ u8 hasBuffer;
    /* 0x114 */ void *buffer;
    /* 0x118 */ u8 compressed;
};
typedef struct Manager {
    /* 0x00000 */ s32 nextRequestId;
    /* 0x00004 */ s32 nextEntryId;
    /* 0x00008 */ s32 requestCount;
    /* 0x0000C */ s32 entryCount;
    /* 0x00010 */ DVDFileInfo fileInfo;
    /* 0x0004C */ u8 fileOpen;
    /* 0x00050 */ Request current;
    /* 0x0016C */ s32 readSize;
    /* 0x00170 */ void *readData;
    /* 0x00174 */ Request requests[512];
    /* 0x23974 */ FileEntry entries[640];
    /* 0x4F574 */ Request *requestHead;
    /* 0x4F578 */ s32 unk4F578;
    /* 0x4F57C */ s32 openError; /* 1 empty file, 2 cannot be opened */
    /* 0x4F580 */ s32 archiveCount;
    /* 0x4F584 */ void *archiveData[20];
    /* 0x4F5D4 */ ARCHandle archives[20];
    /* 0x4F804 */ void *chunkBuffer[2]; /* 0x8000 bytes each */
    /* 0x4F80C */ u32 chunkSize[2];
    /* 0x4F814 */ s32 decodeChunk;
    /* 0x4F818 */ s32 readChunk;
    /* 0x4F81C */ s32 readOffset;
    /* 0x4F820 */ u8 firstChunk;
    /* 0x4F824 */ CXUncompContextLZ uncomp;
    /* 0x4F83C */ s32 driveState;
    /* 0x4F840 */ u8 thread[0x318];
} Manager;
extern u8 g_dvdMutex[];
extern s32 g_dvdStatus;
extern u8 g_fileThreadStop;
s32 OSTryLockMutex(void *mutex);
void OSUnlockMutex(void *mutex);
s32 System_IsExiting(GameSystem *system);
extern GameSystem *g_system;
s32 DVDGetCommandBlockStatus(void *block);
s32 DVDClose(DVDFileInfo *fileInfo);
s32 FileManager_ReadChunk(Manager *self);
void FileManager_AddEntry(Manager *self, char *path, s32 size, void *data, s32 ownsData, s32 requestId);
void FileManager_StartNext(Manager *self);

/* Runs the file loading once per frame: checks the drive, finishes a file that has been read and starts the
 * next request. */
void FileManager_Update(Manager *self) {
    s32 driveStatus = 0;
    s32 status;
    s32 done;

    if (OSTryLockMutex(g_dvdMutex)) {
        driveStatus = g_dvdStatus;
        /* Note that the game is ending. FileManager_ThreadMain does not read this flag. */
        if (System_IsExiting(g_system)) {
            g_fileThreadStop = 1;
        }
        OSUnlockMutex(g_dvdMutex);
    }
    status = driveStatus;
    if (self->fileOpen) {
        status = DVDGetCommandBlockStatus(&self->fileInfo);
        /* Errors of the drive are more important than the state of the running read. */
        if (driveStatus == -1 || driveStatus == 4 || driveStatus == 6 || driveStatus == 11) {
            status = driveStatus;
        }
    }
    self->driveState = 0;
    switch (status) {
    case -1:
        self->driveState = 1;
        break;
    /* The read is done. A compressed file needs more rounds of reading and unpacking. */
    case 0:
        if (self->fileOpen) {
            done = 1;
            if (self->current.compressed) {
                done = FileManager_ReadChunk(self);
            }
            if (done) {
                /* A buffer from the caller is not owned by the entry, so it is not freed later. */
                if (!self->current.hasBuffer) {
                    FileManager_AddEntry(self, self->current.path, self->readSize, self->readData, 1, self->current.id);
                } else {
                    FileManager_AddEntry(self, self->current.path, self->readSize, self->readData, 0, self->current.id);
                }
                DVDClose(&self->fileInfo);
                self->fileOpen = 0;
            }
        }
        break;
    /* driveState tells the error screen what is wrong: 1 fatal error (-1), 2 drive status 4, 3 status 6, 4 status 11. */
    case 4:
        self->driveState = 2;
        break;
    case 6:
        self->driveState = 3;
        break;
    case 11:
        self->driveState = 4;
        break;
    }
    if (!self->fileOpen) {
        FileManager_StartNext(self);
    }
}
