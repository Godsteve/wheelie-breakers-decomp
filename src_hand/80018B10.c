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
