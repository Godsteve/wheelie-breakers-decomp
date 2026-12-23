/* lib/libs/sound_sdy_file_part2.c  0x801E7ACC-0x801E7BEC. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"


/* 801E7ACC size 0xEC proven: own function-name string */
#pragma push
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#pragma pool_strings on
/* order for the thread that loads sound groups */
typedef struct SdyLoadReq { /* size 0x108 */
    /* 0x000 */ volatile u32 type;
    /* 0x004 */ volatile u8 state;
    /* 0x005 */ volatile u8 heapNo;
    /* 0x006 */ volatile u8 group;
    /* 0x007 */ volatile char name[0x101];
} SdyLoadReq;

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

#define TEXT_BANK_NO_MEMORY (lbl_80262DB8 + 0x12D) /* "SOUND ERROR:Sdy_InitBankHeap Can't get heap memory \n" */

#define TEXT_BANK_CREATE (lbl_80262DB8 + 0x162) /* "SOUND ERROR:Sdy_InitBankHeap _LoadInfo[i].m_SoundHeap.Create miss! \n" */

void Sdy_Lock(void);
void Sdy_Unlock(void);
extern SdyLoadReq lbl_803613B8[0x80]; /* waiting group loads */
extern SdyHeap lbl_80340D6C[1]; /* memory for the loaded groups */
void *Sdy_AllocFromHeap_Align(u32 size, s32 align);
void OSPanic(const char *file, int line, const char *format, ...);
s32 nw4r_snd_SoundHeap_Create(SoundHeap *self, void *memory, u32 size);
extern const char lbl_80262DB8[]; /* string pool of this file: file name first */

static inline void ClearLoadRequest(s32 i) {
    lbl_803613B8[i].type = 0;
    lbl_803613B8[i].state = 0;
    lbl_803613B8[i].heapNo = 0;
}

/* Allocates the heap for sound banks and creates a sound heap in it. There is one heap of 0x680000 bytes (6.5
 * MB). Returns 0, or -1 after an error message. */
s32 Sdy_InitBankHeap(void) {
    s32 i;
    u32 size;
    s32 created;
    for (i = 0; i < 1; i++) {
        switch (i) {
        case 0:
            size = 0x680000;
            break;
        }
        lbl_80340D6C[i].memory = Sdy_AllocFromHeap_Align(size, 0x20);
        if (lbl_80340D6C[i].memory == NULL) {
            OSPanic(lbl_80262DB8, 317, TEXT_BANK_NO_MEMORY);
        }
        Sdy_Lock();
        created = nw4r_snd_SoundHeap_Create(&lbl_80340D6C[i].heap, lbl_80340D6C[i].memory, size);
        Sdy_Unlock();
        if (!created) {
            ClearLoadRequest(i);
            OSPanic(lbl_80262DB8, 330, TEXT_BANK_CREATE);
            return -1;
        }
    }
    return 0;
}
#pragma pop

/* 801E7BB8 size 0x34 guess: posts command 0x1B */
typedef struct SdyVec3 {
    f32 x, y, z;
} SdyVec3;

/* one slot of the ring that carries orders from the game threads to the sound thread; volatile because both use it */
typedef struct SdyCmd { /* size 0x144 */
    /* 0x000 */ volatile u32 type;
    /* 0x004 */ volatile u32 handle;
    /* 0x008 */ volatile u8 playerNo;
    /* 0x00C */ volatile s32 arg;            /* fade frames, group, mode ... depends on type */
    /* 0x010 */ volatile u32 soundId;
    /* 0x014 */ volatile f32 volume;
    /* 0x018 */ volatile char name[0x100];
    /* 0x118 */ SdyVec3 position;
    /* 0x124 */ SdyVec3 target;
    /* 0x130 */ SdyVec3 up;
    /* 0x13C */ volatile s32 extraArg;
    /* 0x140 */ volatile u8 auxLevel;
} SdyCmd;

void Sdy_InitCommand(SdyCmd *cmd);
u32 Sdy_PostCommand(SdyCmd *cmd);

/* Orders the file thread to free the bank heap and the sound archive (order 0x1B). */
void Sdy_PostCmd1B(void) {
    SdyCmd cmd;
    Sdy_InitCommand(&cmd);
    cmd.type = 0x1B;
    Sdy_PostCommand(&cmd);
}
