/* game/engine/system_file.c  0x800185AC-0x80018DD4. File name and borders are suggestions; see docs/regions/engine.md. */
#include "wb/engine.h"

s32 DVDGetDriveStatus(void);
void FileManager_Create(void);
s32 FileManager_FindEntry(FileManager *self, s32 arg1, s32 arg2, s32 arg3);
s32 FileManager_GetEntryData(FileManager *self, s32 arg1);
s32 FileManager_GetEntrySize(FileManager *self, s32 arg1);
s32 FileManager_GetEntryStatus(FileManager *self, s32 arg1);
void FileManager_Release(FileManager *self, s32 arg1, s32 arg2);
s32 FileManager_Request(FileManager *self, char *path, void *buffer, s8 priority, u8 useMEM2, u8 byRequestId, u8 compressed);
void *FileManager_ThreadMain(void *arg);
s32 File_GetData(File *self);
s32 File_GetSize(File *self);
s32 File_GetStatus(File *self);
s32 File_IsLoaded(File *self);
File *File_ctor(File *self, char *path, s8 priority);
File *File_ctorBuffer(File *self, char *path, u32 flags, void *buffer, s8 priority);
File *File_ctorEx(File *self, char *path, u8 useMEM2, u8 compressed, s8 priority);
File *File_ctorFlags(File *self, char *path, u32 flags, s8 priority);
File *File_ctorPriority(File *self, char *path, u8 useMEM2, s8 priority);
void *File_dtor(File *self, s32 arg1);
void OSSleepTicks(s64 ticks);
s32 OSTryLockMutex(void *mutex);
void OSUnlockMutex(void *mutex);
void __dl__FPv(s32 arg0);
extern u8 g_dvdMutex[];
extern s32 g_dvdStatus;
extern FileManager *g_fileManager;
s32 operator_new(s32 arg0, s32 arg1);
char *strcpy(char *dst, char *src);

/* 800185AC size 0x74 proven: copies path and requests the file */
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

/* 80018620 size 0x80 tested: variant with one more request argument | live: called with the path of home.csv: path copied, request made, file found; Flags with bit 2 made its own entry by request id, Buffer read the data to the g */
#define FileManager_Request ((s32 (*)(FileManager *self, char *path, void *buffer, s8 priority, u8 useMEM2, u8 option106, u8 compressed))FileManager_Request)
/* Opens a file and chooses the memory: with useMEM2 set, the data is loaded into MEM2. */
File *File_ctorPriority(File *self, char *path, u8 useMEM2, s8 priority) {
    strcpy(self->path, path);
    self->requestId = -1;
    self->entryId = -1;
    self->byRequestId = 0;
    self->requestId = FileManager_Request(g_fileManager, self->path, NULL, priority, useMEM2, 0, 0);
    return self;
}
#undef FileManager_Request

/* 800186A0 size 0xA4 tested: variant with flags | live: called with the path of home.csv: path copied, request made, file found; Flags with bit 2 made its own entry by request id, Buffer read the data to the given address */
#define FileManager_Request ((s32 (*)(FileManager *self, char *path, void *buffer, s8 priority, u8 toMEM2, u8 byRequestId, u8 compressed))FileManager_Request)
/* Opens a file with option flags: 1 = load into MEM2, 2 = keep a separate entry that is found by its request id
 * and not by its path. */
File *File_ctorFlags(File *self, char *path, u32 flags, s8 priority) {
    s32 useMEM2 = 0;
    s32 byRequestId;

    if (flags & 1) {
        useMEM2 = 1;
    }
    byRequestId = 0;
    if (flags & 2) {
        byRequestId = 1;
    }
    strcpy(self->path, path);
    self->byRequestId = byRequestId;
    self->requestId = -1;
    self->entryId = -1;
    self->requestId = FileManager_Request(g_fileManager, self->path, NULL, priority, useMEM2, byRequestId, 0);
    return self;
}
#undef FileManager_Request

/* 80018744 size 0x98 tested: variant with destination buffer | live: called with the path of home.csv: path copied, request made, file found; Flags with bit 2 made its own entry by request id, Buffer read the data to the given ad */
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

/* 800187DC size 0x8C tested: variant with all arguments | live: called with the path of home.csv: path copied, request made, file found; Flags with bit 2 made its own entry by request id, Buffer read the data to the given address */
#define FileManager_Request ((s32 (*)(FileManager *self, char *path, void *buffer, s8 priority, u8 useMEM2, u8 option106, u8 compressed))FileManager_Request)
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
#undef FileManager_Request

/* 80018868 size 0x84 proven: releases the file entry */
void *File_dtor(File *self, s32 arg1) {
    if (self != NULL) {
        if ((s32) self->entryId == -1) {
            self->entryId = FileManager_FindEntry(g_fileManager, self->requestId, (s32) self, (s32) self->byRequestId);
        }
        FileManager_Release(g_fileManager, self->requestId, self->entryId);
        if (arg1 > 0) {
            __dl__FPv((s32) self);
        }
    }
    return self;
}

/* 800188EC size 0x58 proven: resolves entry, returns entry size */
s32 File_GetSize(File *self) {
    if ((s32) self->entryId == -1) {
        self->entryId = FileManager_FindEntry(g_fileManager, self->requestId, (s32) self, (s32) self->byRequestId);
    }
    return FileManager_GetEntrySize(g_fileManager, self->entryId);
}

/* 80018944 size 0x58 tested: resolves entry, returns FileManager_GetEntryStatus | live: 1 while the file was loading, 0 once it was there */
s32 File_GetStatus(File *self) {
    if ((s32) self->entryId == -1) {
        self->entryId = FileManager_FindEntry(g_fileManager, self->requestId, (s32) self, (s32) self->byRequestId);
    }
    return FileManager_GetEntryStatus(g_fileManager, self->entryId);
}

/* 8001899C size 0x6C proven: true when the status is 0 */
s32 File_IsLoaded(File *self) {
    if ((s32) self->entryId == -1) {
        self->entryId = FileManager_FindEntry(g_fileManager, self->requestId, (s32) self, (s32) self->byRequestId);
    }
    if (FileManager_GetEntryStatus(g_fileManager, self->entryId) != 0) {
        return 0;
    }
    return 1;
}

/* 80018A08 size 0x58 proven: resolves entry, returns data pointer */
s32 File_GetData(File *self) {
    if ((s32) self->entryId == -1) {
        self->entryId = FileManager_FindEntry(g_fileManager, self->requestId, (s32) self, (s32) self->byRequestId);
    }
    return FileManager_GetEntryData(g_fileManager, self->entryId);
}

/* 80018A60 size 0x6C proven: OSCreateThread entry, polls DVD status under mutex */
/* Thread that asks for the state of the disc drive about every 16 ms and stores it in g_dvdStatus. The slow
 * question is kept out of the main loop this way. */
void *FileManager_ThreadMain(void *arg) {
    while (1) {
        if (OSTryLockMutex(g_dvdMutex)) {
            g_dvdStatus = DVDGetDriveStatus();
            OSUnlockMutex(g_dvdMutex);
        }
        /* 0x800000F8 holds the bus clock; a quarter of it is the timer clock, so this is 16 ms. */
        OSSleepTicks((s64)16 * (*(u32 *)0x800000F8 / 4 / 1000));
    }
}

/* 80018ACC size 0x44 proven: allocates singleton 803B1EA8 */
#define g_fileManager (*(s32 *)&g_fileManager)
void FileManager_Create(void) {
    s32 temp_r3;

    temp_r3 = operator_new(0x4FB58, 0);
    if (temp_r3 != 0) {
        M2C_FIELD(temp_r3, s32 *, 0x4F580) = 0;
    }
    g_fileManager = temp_r3;
}
#undef g_fileManager

/* 80018B10 size 0x2C4 proven: DVDInit, request list, mutex and thread */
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
    /* 0x4F57C */ s32 driveState;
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
    /* 0x4F83C */ s32 dvdStatus;
    /* 0x4F840 */ u8 thread[0x318];
} Manager;
extern u8 g_dvdMutex[];
extern s32 g_dvdStatus;
extern u8 g_fileThreadStop;
extern u8 lbl_802A4E30[0x1000]; /* stack of the drive status thread */
void DVDInit(void);
void OSInitMutex(void *mutex);
s32 OSCreateThread(void *thread, void *(*func)(void *), void *arg, void *stackTop, u32 stackSize, s32 priority, u16 attr);
s32 OSResumeThread(void *thread);
void *FileManager_ThreadMain(void *arg);
void *operator_new_array(u32 size, s32 useMEM2);

/* Sets up the file manager: empties the 512 requests and 640 loaded entries, starts the disc system and the
 * thread that watches the drive. */
void FileManager_Init(Manager *self) {
    s32 i;

    self->requestCount = 0;
    self->entryCount = 0;
    self->nextRequestId = 0;
    self->nextEntryId = 0;
    self->requestHead = NULL;
    self->unk4F578 = 0;
    /* All load requests are free (id -1). */
    for (i = 0; i < 512; i++) {
        self->requests[i].id = -1;
        self->requests[i].path[0] = 0;
        self->requests[i].priority = -1;
        self->requests[i].prev = NULL;
        self->requests[i].next = NULL;
        self->requests[i].hasBuffer = 0;
        self->requests[i].buffer = NULL;
    }
    /* All places for loaded files are free. */
    for (i = 0; i < 640; i++) {
        self->entries[i].id = -1;
        self->entries[i].path[0] = 0;
        self->entries[i].data = NULL;
        self->entries[i].size = -1;
        self->entries[i].refCount = -1;
        self->entries[i].ownsData = 1;
    }
    self->driveState = 0;
    DVDInit();
    self->fileOpen = 0;
    self->dvdStatus = 0;
    g_dvdStatus = 0;
    g_fileThreadStop = 0;
    OSInitMutex(g_dvdMutex);
    /* Start the thread that watches the drive. */
    OSCreateThread(self->thread, FileManager_ThreadMain, NULL, lbl_802A4E30 + sizeof(lbl_802A4E30), sizeof(lbl_802A4E30), 16, 1);
    OSResumeThread(self->thread);
    /* Two 32 KB buffers used in turn when a compressed file is read. */
    self->chunkBuffer[0] = operator_new_array(0x8000, 0);
    self->chunkBuffer[1] = operator_new_array(0x8000, 0);
}
