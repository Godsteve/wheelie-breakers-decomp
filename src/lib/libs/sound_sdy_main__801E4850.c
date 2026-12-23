/* lib/libs/sound_sdy_main__801E4850.c: Sdy_CreateMainThread. Belongs to lib/libs/sound_sdy_main.c, kept apart because its declarations differ from its neighbours'. */
/* 801E4850 size 0x1D4 likely: creates thread 801E4B74 */
#include "wb/libs.h"

#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#pragma pool_strings on
typedef struct SdyVec3 {
    f32 x, y, z;
} SdyVec3;

/* one slot of the ring that carries orders from the game threads to the sound thread; volatile because both use it */
typedef struct SdyCmd { /* size 0x144 */
    /* 0x000 */ volatile u32 type;
    /* 0x004 */ volatile u32 handle;
    /* 0x008 */ volatile u8 playerNo;
    /* 0x00C */ volatile u32 arg;            /* fade frames, group, mode ... depends on type */
    /* 0x010 */ volatile u32 soundId;
    /* 0x014 */ volatile f32 volume;
    /* 0x018 */ volatile char name[0x100];
    /* 0x118 */ SdyVec3 position;
    /* 0x124 */ SdyVec3 target;
    /* 0x130 */ SdyVec3 up;
    /* 0x13C */ volatile s32 extraArg;
    /* 0x140 */ volatile u8 auxLevel;
} SdyCmd;

typedef struct OSMutex {
    u8 unk0[0x18];
} OSMutex;

typedef struct SdyConfig { /* size 0x18 */
    /* 0x00 */ void *heap;
    /* 0x04 */ u32 heapSize;
    /* 0x08 */ const char *dataPath;
    /* 0x0C */ void *(*alloc)(u32 size);
    /* 0x10 */ void *(*allocAligned)(u32 size, s32 align);
    /* 0x14 */ void (*free)(void *memory);
} SdyConfig;

typedef struct OSThread {
    u8 unk0[0x318];
} OSThread;

extern SdyCmd Sdy_CommandRing[0x100];
extern u32 lbl_803B280C; /* next slot of the ring to fill */
extern u32 lbl_803B2810; /* next slot of the ring to read */
extern volatile u8 lbl_803B2808; /* 1 = driver started */
extern volatile u8 lbl_803B2814; /* 1 = main thread keeps running */
void OSPanic(const char *file, int line, const char *format, ...);
s32 OSCreateThread(OSThread *thread, void *(*func)(void *), void *arg, void *stackTop, u32 stackSize, s32 priority, u16 attr);
s32 OSResumeThread(OSThread *thread);
void OSInitMutex(OSMutex *mutex);
void AIInit(u8 *stack);
void AXInit(void);
void Sdy_SetAllocFunc(void *(*func)(u32 size));
void Sdy_SetAllocAlignFunc(void *(*func)(u32 size, s32 align));
void Sdy_SetFreeFunc(void (*func)(void *memory));
void fn_801E8B3C(void *heap, u32 heapSize); /* does nothing */
OSMutex *Sdy_GetMutex(void);
s32 Sdy_InitPlayWork(void);
s32 Sdy_CreateFileThread(const char *dataPath);
void *Sdy_MainThread(void *arg);
extern OSThread lbl_80320000;
extern u8 lbl_80320318[0x20000]; /* stack of the main thread */

/* Sdy_InitCommand of this file, built in */
static inline void InitCommand(SdyCmd *cmd) {
    if (cmd != NULL) {
        cmd->type = 0;
        cmd->handle = 0;
        cmd->playerNo = 0;
        cmd->arg = 0;
        cmd->soundId = 0;
        cmd->volume = 0.0f;
        cmd->name[0] = 0;
        cmd->position.x = cmd->position.y = cmd->position.z = 0.0f;
        cmd->target.x = cmd->target.y = cmd->target.z = 0.0f;
        cmd->up.x = cmd->up.y = cmd->up.z = 0.0f;
        cmd->extraArg = 0;
        cmd->auxLevel = 2;
    }
}

/* Starts the sound driver: memory functions, audio hardware, the order ring, the sound thread and the file
 * thread. config holds the memory functions, the heap and the path of the sound data. Does nothing when the
 * driver runs already. */
void Sdy_CreateMainThread(SdyConfig *config) {
    s32 i;
    /* 1 = the driver is ready */
    if (lbl_803B2808 == 1) {
        return;
    }
    lbl_803B2808 = 0;
    /* memory comes from the game */
    Sdy_SetAllocFunc(config->alloc);
    Sdy_SetAllocAlignFunc(config->allocAligned);
    Sdy_SetFreeFunc(config->free);
    fn_801E8B3C(config->heap, config->heapSize);
    OSInitMutex(Sdy_GetMutex());
    AIInit(NULL);
    AXInit();
    /* empty ring of 256 orders */
    for (i = 0; i < 0x100; i++) {
        InitCommand(&Sdy_CommandRing[i]);
    }
    Sdy_InitPlayWork();
    /* 2814 = the sound thread shall run, 280C = write position, 2810 = read position of the ring */
    lbl_803B2814 = 0;
    lbl_803B280C = 0;
    lbl_803B2810 = 0;
    /* sound thread, priority 3; the stack is given by its end */
    if (OSCreateThread(&lbl_80320000, Sdy_MainThread, NULL, lbl_80320318 + sizeof(lbl_80320318), sizeof(lbl_80320318), 3, 1) == 0) {
        OSPanic("sdy_drivermain.c", 178, "SOUND ERROR:Can't Create Sdy_MainThread \n");
    } else {
        lbl_803B2814 = 1;
        OSResumeThread(&lbl_80320000);
    }
    Sdy_CreateFileThread(config->dataPath);
    lbl_803B2808 = 1;
}
