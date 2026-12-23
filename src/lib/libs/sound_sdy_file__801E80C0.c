/* lib/libs/sound_sdy_file__801E80C0.c: Sdy_ProcessGroupLoad. Belongs to lib/libs/sound_sdy_file.c, kept apart because its declarations differ from its neighbours'. */
/* 801E80C0 size 0x3FC likely: SoundArchivePlayer LoadGroup with heap save/load state */
#include "wb/libs.h"

#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
/* order for the thread that loads sound groups */
typedef struct SdyLoadReq { /* size 0x108 */
    /* 0x000 */ volatile u32 type;
    /* 0x004 */ volatile u8 state;
    /* 0x005 */ volatile u8 heapNo;
    /* 0x006 */ volatile u8 group;
    /* 0x007 */ volatile char name[0x101];
} SdyLoadReq;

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
extern SdyLoadReq lbl_803613B8[0x80]; /* waiting group loads */
extern volatile u8 lbl_803B2824; /* 1 = file thread keeps running */
extern volatile u8 lbl_803B2825; /* archive: 0 closed, 1 ready, 2 failed */
extern SdyHeap lbl_80340D6C[1]; /* memory for the loaded groups */
s32 Sdy_ResetBankHeaps(void);
s32 Sdy_IsPlayerBusy(u8 playerNo);
void Clear__Q34nw4r3snd9SoundHeapFv(SoundHeap *self);
s32 SaveState__Q34nw4r3snd9SoundHeapFv(SoundHeap *self);
void LoadState__Q34nw4r3snd9SoundHeapFi(SoundHeap *self, s32 level);
s32 LoadGroup__Q34nw4r3snd18SoundArchivePlayerFUlPQ34nw4r3snd22SoundMemoryAllocatableUl(SoundArchivePlayer *self, u32 group, SoundHeap *heap, u32 blockBytes);
SoundArchivePlayer *Sdy_GetSoundArchivePlayer(void);

static inline void ClearLoadRequest(s32 i) {
    lbl_803613B8[i].type = 0;
    lbl_803613B8[i].state = 0;
    lbl_803613B8[i].heapNo = 0;
}
static inline void ClearHeap(s32 heapNo) {
    SdyHeap *heap = &lbl_80340D6C[heapNo];
    s32 i;
    for (i = 0; i < SDY_HEAP_GROUPS; i++) {
        heap->groups[i] = -1;
    }
    heap->groupCount = 0;
    Sdy_Lock();
    Clear__Q34nw4r3snd9SoundHeapFv(&heap->heap);
    Sdy_Unlock();
}

/* File thread: works on all load requests: load a sound group, unload the last one or all, free the archive, or
 * end the thread. */
void Sdy_ProcessGroupLoad(void) {
    u32 i;
    u32 count;
    for (i = 0; i < 0x80; i++) {
        SdyLoadReq *req = &lbl_803613B8[i];
        switch (req->type) {
        case 1:
            /* request 1: load a group; state 1 = waiting, 2 = loading */
            if (req->state != 1) {
                break;
            }
            switch (req->state) {
            case 1: {
                SoundArchivePlayer *player;
                SoundHeap *heap;
                u8 archiveState;
                /* no room in the list of groups */
                if (lbl_80340D6C[req->heapNo].groupCount == SDY_HEAP_GROUPS) {
                    ClearLoadRequest(i);
                    return;
                }
                archiveState = lbl_803B2825;
                req->state = 2;
                if (archiveState == 2) {
                    ClearLoadRequest(i);
                    return;
                }
                player = Sdy_GetSoundArchivePlayer();
                Sdy_Lock();
                /* remember how full the heap was, so that this group can be unloaded again */
                lbl_80340D6C[req->heapNo].level = SaveState__Q34nw4r3snd9SoundHeapFv(&lbl_80340D6C[req->heapNo].heap);
                Sdy_Unlock();
                heap = &lbl_80340D6C[req->heapNo].heap;
                LoadGroup__Q34nw4r3snd18SoundArchivePlayerFUlPQ34nw4r3snd22SoundMemoryAllocatableUl(player, req->group, heap, 0);
                /* enter the group in the list; state 3 = loaded */
                count = lbl_80340D6C[req->heapNo].groupCount;
                lbl_80340D6C[req->heapNo].groups[count] = req->group;
                lbl_80340D6C[req->heapNo].groupCount++;
                req->type = 0;
                req->state = 0;
                req->heapNo = 0;
                req->state = 3;
                break;
            }
            }
            break;
        /* request 5: unload the last group, but only when the player with the number of the heap is not in use */
        case 5:
            if (Sdy_IsPlayerBusy(req->heapNo) != 0) {
                break;
            }
            if (lbl_80340D6C[req->heapNo].groupCount == 0) {
                ClearLoadRequest(i);
                return;
            }
            Sdy_Lock();
            LoadState__Q34nw4r3snd9SoundHeapFi(&lbl_80340D6C[req->heapNo].heap, lbl_80340D6C[req->heapNo].level);
            Sdy_Unlock();
            count = lbl_80340D6C[req->heapNo].groupCount;
            lbl_80340D6C[req->heapNo].groups[count - 1] = -1;
            lbl_80340D6C[req->heapNo].groupCount--;
            req->type = 0;
            req->state = 0;
            req->heapNo = 0;
            break;
        /* request 0x1B: free everything */
        case 0x1B:
            Sdy_ResetBankHeaps();
            req->type = 0;
            req->state = 0;
            req->heapNo = 0;
            break;
        /* request 9: end the thread */
        case 9:
            req->type = 0;
            req->state = 0;
            lbl_803B2824 = 0;
            req->heapNo = 0;
            break;
        /* request 0x1C: empty the whole heap, when the player with the number of the heap is not in use */
        case 0x1C:
            if (Sdy_IsPlayerBusy(req->heapNo) != 0) {
                break;
            }
            if (lbl_80340D6C[req->heapNo].groupCount == 0) {
                ClearLoadRequest(i);
                return;
            }
            ClearHeap(req->heapNo);
            req->type = 0;
            req->state = 0;
            req->heapNo = 0;
            break;
        }
    }
}
