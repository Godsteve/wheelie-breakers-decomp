/* game/engine/system_file__80019D30.c: FileManager_ReadChunk. Belongs to game/engine/system_file.c, kept apart because its declarations differ from its neighbours'. */
/* 80019D30 size 0x1EC proven: DVD reads of 32 KB with optional decompression */
#include "wb/engine.h"

#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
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
u32 CXGetUncompressedSize(const void *src);
void *Memory_AllocAlignedMEM2(u32 size, s32 align);
void *operator_new_array(u32 size, s32 useMEM2);
void CXInitUncompContextLZ(CXUncompContextLZ *context, void *dest);
s32 CXReadUncompLZ(CXUncompContextLZ *context, const void *data, u32 size);
void DCFlushRange(void *start, u32 size);
s32 DVDReadAsyncPrio(DVDFileInfo *fileInfo, void *addr, s32 length, s32 offset, void *callback, s32 priority);

static inline s32 CXIsBusyUncompLZ(const CXUncompContextLZ *context) {
    return context->bytesLeft > 0 || context->headerSize != 0;
}

static inline u32 AlignSize32(u32 size) {
    return size % 32 == 0 ? size : (size / 32 + 1) * 32;
}

/* Reads and unpacks the next piece of a compressed file. While the disc fills one 32 KB buffer, the other one
 * is unpacked. Returns 1 when the whole file is ready. */
s32 FileManager_ReadChunk(Manager *self) {
    /* First piece: read the unpacked size from the header and get the memory for it. */
    if (self->firstChunk) {
        u32 size;
        void *data;

        self->firstChunk = 0;
        size = AlignSize32(CXGetUncompressedSize(self->chunkBuffer[self->decodeChunk]));
        self->readSize = size;
        if (!self->current.hasBuffer) {
            if (self->current.useMEM2) {
                data = Memory_AllocAlignedMEM2(size, 32);
            } else {
                data = operator_new_array(size, 0);
            }
        } else {
            data = self->current.buffer;
        }
        self->readData = data;
        CXInitUncompContextLZ(&self->uncomp, self->readData);
    }
    /* Everything is unpacked: write it back from the cache to memory. */
    if (!CXIsBusyUncompLZ(&self->uncomp)) {
        DCFlushRange(self->readData, self->readSize);
        return 1;
    }
    /* Bytes still to be read, rounded up to 32 and at most 32 KB. */
    self->chunkSize[self->readChunk] = (self->fileInfo.length - self->readOffset + 31) & ~31;
    if (self->chunkSize[self->readChunk] > 0x8000) {
        self->chunkSize[self->readChunk] = 0x8000;
    }
    if (self->chunkSize[self->readChunk] != 0) {
        DVDReadAsyncPrio(&self->fileInfo, self->chunkBuffer[self->readChunk], self->chunkSize[self->readChunk], self->readOffset, NULL, 2);
        self->readOffset += self->chunkSize[self->readChunk];
    }
    CXReadUncompLZ(&self->uncomp, self->chunkBuffer[self->decodeChunk], self->chunkSize[self->decodeChunk]);
    /* Swap the two buffers. */
    self->decodeChunk = self->decodeChunk == 0;
    self->readChunk = self->readChunk == 0;
    return 0;
}
