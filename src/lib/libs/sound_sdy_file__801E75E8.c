/* lib/libs/sound_sdy_file__801E75E8.c: Sdy_CreateFileThread. Belongs to lib/libs/sound_sdy_file.c, kept apart because its declarations differ from its neighbours'. */
/* 801E75E8 size 0x290 proven: own function-name string */
#include "wb/libs.h"

#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#pragma pool_strings on
#pragma cplusplus on
extern "C" {
/* order for the thread that loads sound groups */
typedef struct SdyLoadReq { /* size 0x108 */
    /* 0x000 */ volatile u32 type;
    /* 0x004 */ volatile u8 state;
    /* 0x005 */ volatile u8 heapNo;
    /* 0x006 */ volatile u8 group;
    /* 0x007 */ volatile char name[0x101];
} SdyLoadReq;

typedef struct DvdSoundArchive { /* size 0x18C */
    /* 0x000 */ u8 unk0[0x124];
    /* 0x124 */ u32 headerSize;
    /* 0x128 */ u8 unk128[0x64];
} DvdSoundArchive;

typedef struct SoundHeap { /* size 0x2C */
    u8 unk0[0x2C];
} SoundHeap;

#define SDY_HEAP_GROUPS 0x7F
/* memory for loaded sound groups, used like a stack */
typedef struct SdyHeap { /* size 0x234 */
    /* 0x000 */ void *memory;
    /* 0x004 */ s32 level;          /* heap state saved before the last load */
    /* 0x008 */ SoundHeap heap;
    /* 0x034 */ s32 groups[SDY_HEAP_GROUPS];   /* loaded groups, -1 = free */
    /* 0x230 */ u32 groupCount;
} SdyHeap;

typedef struct OSThread {
    u8 unk0[0x318];
} OSThread;

extern volatile u8 lbl_803B2824; /* 1 = file thread keeps running */
extern volatile u8 lbl_803B2825; /* archive: 0 closed, 1 ready, 2 failed */
void OSPanic(const char *file, int line, const char *format, ...);
s32 OSCreateThread(OSThread *thread, void *(*func)(void *), void *arg, void *stackTop, u32 stackSize, s32 priority, u16 attr);
s32 OSResumeThread(OSThread *thread);
char *strcpy(char *dst, const char *src);
void DVDInit(void);
void *Sdy_FileThread(void *arg);
/* the zero-filled data of sound/sdy_file.c, in its original order */
static u32 sArchiveGuard[3] = {0};
static DvdSoundArchive Sdy_SoundArchive = {0};
static u32 sHeapsGuard[3] = {0};
static SdyHeap lbl_80340D6C[1] = {0}; /* memory for the loaded groups */
static char lbl_80340FA0[0x100] = {0}; /* folder of the sound archive */
static OSThread lbl_803410A0 = {0};
static u8 lbl_803413B8[0x20000] = {0}; /* stack of the file thread */
static SdyLoadReq lbl_803613B8[0x80] = {0}; /* waiting group loads */

/* Starts the file part of the sound driver: remembers the path of the sound data, empties the load requests and
 * the heap record, and starts the file thread. Returns 0, or -1 when the thread cannot be made. */
s32 Sdy_CreateFileThread(const char *dataPath) {
    s32 i;
    s32 heapNo;
    SdyHeap *heap;
    DVDInit();
    /* 2824 = the file thread shall run, 2825 = its state (0 starting, 1 ready, 2 failed) */
    lbl_803B2824 = 0;
    lbl_803B2825 = 0;
    if (dataPath != NULL) {
        strcpy(lbl_80340FA0, dataPath);
    }
    /* 128 load requests */
    for (i = 0; i < 0x80; i++) {
        lbl_803613B8[i].state = 0;
        lbl_803613B8[i].heapNo = 0;
        lbl_803613B8[i].name[0] = 0;
    }
    /* there is only one heap; -1 = no sound group in this place */
    for (heapNo = 0; heapNo < 1; heapNo++) {
        heap = &lbl_80340D6C[heapNo];
        for (i = 0; i < SDY_HEAP_GROUPS; i++) {
            heap->groups[i] = -1;
        }
        heap->level = 0;
        heap->groupCount = 0;
    }
    /* file thread, priority 4; the stack is given by its end */
    if (OSCreateThread(&lbl_803410A0, Sdy_FileThread, NULL, lbl_803413B8 + sizeof(lbl_803413B8), sizeof(lbl_803413B8), 4, 1) == 0) {
        OSPanic("sdy_file.c", 140, "SOUND ERROR:Can't Create Sdy_FileThread \n\n");
        return -1;
    }
    lbl_803B2824 = 1;
    OSResumeThread(&lbl_803410A0);
    return 0;
}
}
#pragma cplusplus reset
