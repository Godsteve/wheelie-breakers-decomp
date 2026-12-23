/* lib/libs/sound_sdy_file__801E7D10.c: Sdy_ResetBankHeaps. Belongs to lib/libs/sound_sdy_file.c, kept apart because its declarations differ from its neighbours'. */
/* 801E7D10 size 0x184 likely: destroys heaps, shuts archive player down */
#include "wb/libs.h"

#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
typedef struct SoundArchivePlayer { /* size 0xE8 */
    u8 unk0[0xE8];
} SoundArchivePlayer;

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

void Sdy_Lock(void);
void Sdy_Unlock(void);
extern volatile u8 lbl_803B2825; /* archive: 0 closed, 1 ready, 2 failed */
extern SdyHeap lbl_80340D6C[1]; /* memory for the loaded groups */
void Sdy_FreeToHeap(void *p);
extern void *lbl_803B2818; /* header of the sound archive */
extern void *lbl_803B281C; /* memory of the archive player */
extern void *lbl_803B2820; /* stream buffer of the archive player */
void nw4r_snd_SoundHeap_Destroy(SoundHeap *self);
void Clear__Q34nw4r3snd9SoundHeapFv(SoundHeap *self);
void nw4r_snd_SoundArchivePlayer_Shutdown(SoundArchivePlayer *self);
SoundArchivePlayer *Sdy_GetSoundArchivePlayer(void);

static inline void InitHeapGroups(s32 heapNo) {
    s32 i;
    for (i = 0; i < SDY_HEAP_GROUPS; i++) {
        lbl_80340D6C[heapNo].groups[i] = -1;
    }
    lbl_80340D6C[heapNo].groupCount = 0;
}

/* Frees everything that the file part has loaded: the bank heap, the archive player and the header of the
 * archive. Always returns 0. */
s32 Sdy_ResetBankHeaps(void) {
    SoundArchivePlayer *player;
    s32 i;
    u8 state = lbl_803B2825;
    lbl_803B2825 = 0;
    /* the heap exists only when the start was successful */
    if (state == 1) {
        for (i = 0; i < 1; i++) {
            InitHeapGroups(i);
            Sdy_Lock();
            Clear__Q34nw4r3snd9SoundHeapFv(&lbl_80340D6C[i].heap);
            Sdy_Unlock();
            Sdy_Lock();
            nw4r_snd_SoundHeap_Destroy(&lbl_80340D6C[i].heap);
            Sdy_Unlock();
            Sdy_FreeToHeap(lbl_80340D6C[i].memory);
        }
    }
    player = Sdy_GetSoundArchivePlayer();
    Sdy_Lock();
    /* then the player, its two buffers and the archive header */
    nw4r_snd_SoundArchivePlayer_Shutdown(player);
    Sdy_Unlock();
    Sdy_FreeToHeap(lbl_803B281C);
    Sdy_FreeToHeap(lbl_803B2820);
    Sdy_FreeToHeap(lbl_803B2818);
    return 0;
}
