/* game/engine/system_file_part2.c  0x80018F78-0x8001933C. File name and borders are suggestions; see docs/regions/engine.md. */
#include "wb/engine.h"


/* 80018F78 size 0x3C4 proven: opens the first queued request and starts reading */
#if 0 /* draft, nearly the same, see docs/PATTERNS.md */
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
typedef struct DVDFileInfo {
    /* 0x00 */ u8 commandBlock[0x30];
    /* 0x30 */ u32 startAddr;
    /* 0x34 */ s32 length;
    /* 0x38 */ void *callback;
} DVDFileInfo;
/* Files inside an archive that is already in memory. */
typedef struct ARCHandle { u8 data[0x1C]; } ARCHandle;
typedef struct ARCFileInfo {
    /* 0x0 */ ARCHandle *handle;
    /* 0x4 */ u32 startOffset;
    /* 0x8 */ u32 length;
} ARCFileInfo;
/* State of the unpacking of a compressed file. */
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
/* One file that was asked for. */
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
void *memcpy(void *dst, const void *src, u32 size);
s32 strcmp(const char *a, const char *b);
void FileManager_RemoveRequest(Manager *self, s32 id);
s32 ARCOpen(ARCHandle *handle, const char *path, ARCFileInfo *info);
u32 ARCGetLength(ARCFileInfo *info);
void *ARCGetStartAddrInMem(ARCFileInfo *info);
s32 ARCClose(ARCFileInfo *info);
void FileManager_AddEntry(Manager *self, char *path, s32 size, void *data, s32 ownsData, s32 requestId);
s32 DVDOpen(const char *path, DVDFileInfo *fileInfo);
s32 DVDReadAsyncPrio(DVDFileInfo *fileInfo, void *addr, s32 length, s32 offset, void *callback, s32 priority);
void *Memory_AllocAlignedMEM2(u32 size, s32 align);
void *operator_new_array(u32 size, s32 useMEM2);

/* The loaded file with this id, or NULL. */
static inline FileEntry *FileManager_GetEntry(Manager *self, s32 id) {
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

/* The id of the loaded file with this path, or -1. */
static inline s32 FileManager_FindEntryByPath(Manager *self, const char *path) {
    FileEntry *entry;
    s32 id;
    s32 i;

    for (i = 0; i < 640; i++) {
        entry = &self->entries[i];
        id = entry->id;
        if (id != -1 && strcmp(entry->path, path) == 0) {
            return id;
        }
    }
    return -1;
}

/* Rounds up to 32 bytes; the drive reads only such blocks. */
static inline s32 AlignSize32(s32 size) {
    if (size % 32 == 0) {
        return size;
    }
    return (size / 32 + 1) * 32;
}

/* Looks for the current file in the open archives. The entry then points into the archive and does not own the
 * data. Returns 1 when the file was found. */
static inline s32 FileManager_LoadFromArchive(Manager *self) {
    s32 size;
    s32 i;
    s32 loaded;
    ARCFileInfo info;

    loaded = 0;
    for (i = 0; i < self->archiveCount; i++) {
        if (ARCOpen(&self->archives[i], self->current.path, &info)) {
            void *data;

            size = ARCGetLength(&info);
            data = ARCGetStartAddrInMem(&info);
            FileManager_AddEntry(self, self->current.path, size, data, 0, self->current.id);
            ARCClose(&info);
            loaded |= 1;
            break;
        }
    }
    return loaded;
}

/* Takes the first request from the queue. A file that is already loaded gets one more user, a file from an open
 * archive is ready at once, and for any other file a read from the disc is started.
 * Not finished: the file size behind ARCGetLength must be in register r28, it is in r27. */
void FileManager_StartNext(Manager *self) {
    FileEntry *entry;
    s32 hasRequest = 0;
    s32 size;
    void *data;

    /* After an error nothing more is loaded. */
    if (self->openError != 0) {
        return;
    }
    entry = NULL;
    /* Go on until a file must be read from the disc, a file is already loaded or the queue is empty. */
    while (1) {
        /* Copy the first request and take it out of the queue. */
        if (self->requestHead != NULL) {
            hasRequest = 1;
            memcpy(&self->current, self->requestHead, sizeof(Request));
            FileManager_RemoveRequest(self, self->requestHead->id);
        }
        if (!hasRequest) {
            return;
        }
        /* Already loaded? A file for a buffer of the caller, or with option106, is always loaded anew. */
        if (!self->current.hasBuffer && !self->current.option106) {
            s32 id = FileManager_FindEntryByPath(self, self->current.path);
            if (id != -1) {
                entry = FileManager_GetEntry(self, id);
            }
            /* Only entries that own their data can be shared. */
            if (entry != NULL && entry->ownsData) {
                entry->refCount++;
            } else {
                entry = NULL;
            }
        }
        /* Nothing to load; the next request waits for the next call. */
        if (entry != NULL) {
            return;
        }
        /* A file from an archive is ready, so take the next request. Otherwise read from the disc. */
        if (!FileManager_LoadFromArchive(self)) {
            break;
        }
        hasRequest = 0;
        entry = NULL;
    }
    /* A compressed file is read in pieces with two buffers. The first piece is only 32 bytes long; FileManager_Update
     * goes on with the rest. */
    if (self->current.compressed) {
        if (!DVDOpen(self->current.path, &self->fileInfo)) {
            self->openError = 2;
            return;
        }
        self->decodeChunk = 0;
        self->readChunk = 1;
        self->chunkSize[self->decodeChunk] = 32;
        self->readOffset = 32;
        self->firstChunk = 1;
        DVDReadAsyncPrio(&self->fileInfo, self->chunkBuffer[self->decodeChunk], self->chunkSize[self->decodeChunk], 0, NULL, 2);
        self->fileOpen = 1;
    } else {
        if (!DVDOpen(self->current.path, &self->fileInfo)) {
            self->openError = 2;
            return;
        }
        /* A plain file is read in one go. */
        size = self->fileInfo.length;
        size = AlignSize32(size);
        if (size == -1) {
            self->openError = 1;
            return;
        }
        self->readSize = size;
        /* Use the buffer of the caller, or get new memory for the file. */
        if (!self->current.hasBuffer) {
            if (self->current.useMEM2) {
                data = Memory_AllocAlignedMEM2(size, 32);
            } else {
                data = operator_new_array(size, 0);
            }
        } else {
            data = self->current.buffer;
        }
        /* FileManager_Update makes the entry when the read is done. */
        self->readData = data;
        DVDReadAsyncPrio(&self->fileInfo, data, size, 0, NULL, 2);
        self->fileOpen = 1;
    }
}
#endif
