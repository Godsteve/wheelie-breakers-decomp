/* lib/libs/sound_sdy_file__801E8A70.c: __sinit_sdy_file_cpp. Belongs to lib/libs/sound_sdy_file.c, kept apart because its declarations differ from its neighbours'. */
/* 801E8A70 size 0x70 proven: listed in the .ctors table at 80243414; static initialiser */
#include "wb/libs.h"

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

void *__register_global_object(void *object, void *destructor, void *registration);
void *__ct__Q34nw4r3snd15DvdSoundArchiveFv(DvdSoundArchive *self);
void __dt__Q34nw4r3snd15DvdSoundArchiveFv(void *self, s16 flags);
void *__ct__Q34nw4r3snd9SoundHeapFv(SoundHeap *self);
void Sdy_BankHeapElement_dtor(void *self, s16 flags);
/* the zero-filled data of sound/sdy_file.c, in its original order */
static u32 sArchiveGuard[3] = {0};
static DvdSoundArchive Sdy_SoundArchive = {0};
static u32 sHeapsGuard[3] = {0};
static SdyHeap lbl_80340D6C[1] = {0}; /* memory for the loaded groups */
static char lbl_80340FA0[0x100] = {0}; /* folder of the sound archive */
static OSThread lbl_803410A0 = {0};
static u8 lbl_803413B8[0x20000] = {0}; /* stack of the file thread */
static SdyLoadReq lbl_803613B8[0x80] = {0}; /* waiting group loads */

/* Start-up code of the file: constructs the sound archive and the bank heap and registers their destructors. */
void __sinit_sdy_file_cpp(void) {
    __ct__Q34nw4r3snd15DvdSoundArchiveFv(&Sdy_SoundArchive);
    __register_global_object(&Sdy_SoundArchive, (void *)__dt__Q34nw4r3snd15DvdSoundArchiveFv, sArchiveGuard);
    __ct__Q34nw4r3snd9SoundHeapFv(&lbl_80340D6C[0].heap);
    __register_global_object(&lbl_80340D6C[0], (void *)Sdy_BankHeapElement_dtor, sHeapsGuard);
}
}
#pragma cplusplus reset
