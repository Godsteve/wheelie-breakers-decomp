/* lib/libs/sound_sdy_play_3__801EE058.c: Sdy_LimitVoicesC. Belongs to lib/libs/sound_sdy_play_3.c, kept apart because its declarations differ from its neighbours'. */
/* 801EE058 size 0x200 guess: voice limit helper */
#include "wb/libs.h"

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

typedef struct SoundHandle {
    struct NwBasicSound *sound;
} SoundHandle;

/* one of the 0x100 slots of the sound thread; the game threads look at them too, so the plain fields are volatile */
typedef struct SdyReq { /* size 0x50 */
    /* 0x00 */ volatile u32 type;
    /* 0x04 */ volatile u32 handle;
    /* 0x08 */ volatile u32 soundId;
    /* 0x0C */ volatile u8 playerNo;
    /* 0x0D */ volatile u8 state;            /* 1 new, 2 started, 3 and 4 playing, 5 failed */
    /* 0x10 */ volatile s32 arg;
    /* 0x14 */ volatile f32 volume;
    /* 0x18 */ volatile u8 category;
    /* 0x1C */ SoundHandle sound;
    /* 0x20 */ struct NwSound3DActor *actor;
    /* 0x24 */ SdyVec3 position;
    /* 0x30 */ SdyVec3 target;
    /* 0x3C */ SdyVec3 up;
    /* 0x48 */ volatile u32 flags;
    /* 0x4C */ volatile u8 auxLevel;
} SdyReq;

extern SdyReq Sdy_RequestTable[0x100];
SdyCmd *Sdy_GetCommandRing(void);
u8 Sdy_LookupPriority(u32 soundId, s32 looped, u32 is3D);

/* Compares a priority with all waiting and active sounds with the ids 0xEA to 0x3C4 (voices). Returns -1 when
 * one of them has a smaller priority number, else 1. */
s8 Sdy_LimitVoicesC(u32 priority) {
    SdyCmd *ring = Sdy_GetCommandRing();
    s32 i;
    for (i = 0; i < 0x100; i++) {
        /* orders in the ring, first plain sounds, then 3D sounds */
        if (ring[i].type == 2 || ring[i].type == 0xF) {
            if (ring[i].soundId >= 0xEA && ring[i].soundId <= 0x3C4) {
                if (Sdy_LookupPriority(ring[i].soundId, ring[i].auxLevel, 0) < priority) {
                    return -1;
                }
            }
        } else if (ring[i].type == 3 || ring[i].type == 0x10) {
            if (ring[i].soundId >= 0xEA && ring[i].soundId <= 0x3C4) {
                if (Sdy_LookupPriority(ring[i].soundId, ring[i].auxLevel, 1) < priority) {
                    return -1;
                }
            }
        }
    }
    for (i = 0; i < 0x100; i++) {
        SdyReq *req = &Sdy_RequestTable[i];
        /* the same for sounds that are already in the request table */
        if (req->handle != 0 && (req->state == 4 || req->state == 1 || req->state == 2 || req->state == 3)) {
            if (req->type == 2 || req->type == 0xF) {
                if (req->soundId >= 0xEA && req->soundId <= 0x3C4) {
                    if (Sdy_LookupPriority(req->soundId, req->auxLevel, 0) < priority) {
                        return -1;
                    }
                }
            } else if (req->type == 0x10 || req->type == 3) {
                if (req->soundId >= 0xEA && req->soundId <= 0x3C4) {
                    if (Sdy_LookupPriority(req->soundId, req->auxLevel, 1) < priority) {
                        return -1;
                    }
                }
            }
        }
    }
    return 1;
}
