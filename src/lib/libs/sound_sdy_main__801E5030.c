/* lib/libs/sound_sdy_main__801E5030.c: Sdy_PostCommand. Belongs to lib/libs/sound_sdy_main.c, kept apart because its declarations differ from its neighbours'. */
/* 801E5030 size 0x940 likely: ring of 0x100 commands at 8030BC00 */
#include "wb/libs.h"

#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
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

extern SdyCmd Sdy_CommandRing[0x100];
extern u32 lbl_803B280C; /* next slot of the ring to fill */
extern u32 lbl_803B2810; /* next slot of the ring to read */
extern volatile u8 lbl_803B2808; /* 1 = driver started */
u8 Sdy_GetFileState(void);
char *strcpy(char *dst, const char *src);
void DCFlushRange(void *p, u32 size);
s32 Sdy_CheckPlaying(u32 handle);
u32 Sdy_GetSoundIdByHandle(u32 handle);
extern volatile u32 lbl_803B1DB8; /* handle for the next sound */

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
static inline s32 CheckReady(void) {
    return Sdy_GetFileState() != 0 ? lbl_803B2808 : 0;
}
static inline void ClampVolume(SdyCmd *cmd) {
    if (cmd->volume > 1.0f) {
        cmd->volume = 1.0f;
    } else if (cmd->volume < 0.0f) {
        cmd->volume = 0.0f;
    }
}

/* Puts an order into the ring for the sound thread, after checking its values. Only the fields that belong to
 * the type are copied. Returns the handle of the order (a new one for play orders), or -1 when it was refused. */
u32 Sdy_PostCommand(SdyCmd *cmd) {
    SdyCmd *slot;
    u32 handle;
    u32 next;
    if (cmd == NULL) {
        return -1;
    }
    if (!CheckReady()) {
        return -1;
    }
    if (lbl_803B280C + 1 == lbl_803B2810 || lbl_803B280C - 0x100 == lbl_803B2810) {
        return -1; /* the ring is full */
    }
    /* free slot at the write position; 2810 is the read position */
    slot = &Sdy_CommandRing[lbl_803B280C];
    slot->type = cmd->type;
    strcpy((char *)slot->name, (char *)cmd->name);
    DCFlushRange(slot, sizeof(SdyCmd));
    switch (slot->type) {
    case 2:
    case 3:
    case 0xF:
    case 0x10:
        /* 2, 3, 0xF, 0x10: play or prepare. Find a handle that no sound uses; -2 and -1 are left out */
        while (Sdy_CheckPlaying(lbl_803B1DB8) != 0) {
            if (++lbl_803B1DB8 >= 0xFFFFFFFE) {
                lbl_803B1DB8 = 1;
            }
        }
        next = lbl_803B1DB8;
        slot->handle = lbl_803B1DB8;
        next++;
        lbl_803B1DB8 = next;
        if (next >= 0xFFFFFFFE) {
            lbl_803B1DB8 = 1;
        }
        slot->soundId = cmd->soundId;
        slot->arg = cmd->arg;
        slot->volume = cmd->volume;
        /* keep the volume in its bounds */
        ClampVolume(slot);
        if (slot->type == 3 || slot->type == 0x10) {
            slot->position.x = cmd->position.x;
            slot->position.y = cmd->position.y;
            slot->position.z = cmd->position.z;
        } else if (slot->type == 2 || slot->type == 0xF) {
            /* a plain sound keeps its pan here, -1 to 1 */
            slot->position.x = cmd->position.x; /* pan */
            if (slot->position.x != 0.0f) {
                if (slot->position.x > 1.0f) {
                    slot->position.x = 1.0f;
                } else if (slot->position.x < -1.0f) {
                    slot->position.x = -1.0f;
                }
            }
        }
        /* 0 no loop, 1 loop, 2 not said */
        if (cmd->auxLevel < 3) {
            slot->auxLevel = cmd->auxLevel;
        } else {
            slot->auxLevel = 2;
        }
        break;
    case 0x11:
        slot->handle = cmd->handle;
        break;
    case 4:
        slot->handle = cmd->handle;
        slot->arg = cmd->arg;
        /* 4: stop; the handle also gives the sound id */
        slot->soundId = Sdy_GetSoundIdByHandle(slot->handle);
        break;
    case 1:
        /* 1: load a group; only group 0 is allowed */
        if (cmd->arg != 0) {
            InitCommand(cmd);
            return -1;
        }
        slot->arg = cmd->arg;
        break;
    case 5:
        /* 5: unload the last group; only heap 0 is allowed */
        if (cmd->playerNo != 0) {
            InitCommand(cmd);
            return -1;
        }
        slot->playerNo = cmd->playerNo;
        break;
    case 7:
    case 8:
    case 9:
        break;
    case 0xA:
        slot->arg = cmd->arg;
        break;
    case 0xB:
        slot->playerNo = cmd->playerNo;
        break;
    case 0xC:
        /* 0xC: stop a category */
        if (cmd->playerNo >= 6) {
            return -1;
        }
        slot->playerNo = cmd->playerNo;
        slot->arg = cmd->arg;
        break;
    case 0xD:
        /* 0xD: move a 3D sound; the handle must be valid */
        if (cmd->handle == 0xFFFFFFFF) {
            InitCommand(cmd);
            return -1;
        }
        slot->handle = cmd->handle;
        slot->position.x = cmd->position.x;
        slot->position.y = cmd->position.y;
        slot->position.z = cmd->position.z;
        break;
    case 0xE:
        slot->arg = cmd->arg;
        slot->position.x = cmd->position.x;
        slot->position.y = cmd->position.y;
        slot->position.z = cmd->position.z;
        slot->target.x = cmd->target.x;
        slot->target.y = cmd->target.y;
        slot->target.z = cmd->target.z;
        slot->up.x = cmd->up.x;
        slot->up.y = cmd->up.y;
        slot->up.z = cmd->up.z;
        break;
    case 0x12:
        slot->handle = cmd->handle;
        slot->volume = cmd->volume;
        ClampVolume(slot);
        slot->arg = cmd->arg;
        break;
    case 0x13:
        /* 0x13: volume of sound effects, music or voices */
        if (cmd->playerNo >= 3) {
            return -1;
        }
        slot->playerNo = cmd->playerNo;
        slot->volume = cmd->volume;
        ClampVolume(slot);
        slot->arg = cmd->arg;
        break;
    case 0x14:
        break;
    case 0x15:
        slot->handle = cmd->handle;
        slot->arg = cmd->arg;
        break;
    case 0x16:
        slot->arg = cmd->arg;
        slot->volume = cmd->volume;
        break;
    case 0x17:
        slot->handle = cmd->handle;
        slot->arg = cmd->arg;
        break;
    case 0x18:
        slot->playerNo = cmd->playerNo;
        slot->arg = cmd->arg;
        break;
    case 0x19:
        slot->arg = cmd->arg;
        break;
    case 0x1A:
        slot->handle = cmd->handle;
        slot->volume = cmd->volume;
        break;
    case 0x1B:
        break;
    case 0x1C:
        slot->playerNo = cmd->playerNo;
        break;
    case 0x1D:
        /* 0x1D: one to four listeners */
        if (cmd->arg <= 4 && cmd->arg >= 1) {
            slot->arg = cmd->arg;
        } else {
            InitCommand(cmd);
            return -1;
        }
        break;
    case 0x1E:
        slot->arg = cmd->arg;
        slot->extraArg = cmd->extraArg;
        break;
    case 0x1F:
        /* 0x1F: output mode; only the modes 0 and 3 are allowed */
        switch (cmd->arg) {
        case 0:
            break;
        case 1:
            InitCommand(cmd);
            return -1;
        case 2:
            InitCommand(cmd);
            return -1;
        case 3:
            break;
        default:
            InitCommand(cmd);
            return -1;
        }
        slot->arg = cmd->arg;
        break;
    case 0x20:
        slot->arg = cmd->arg;
        break;
    case 0x21:
        slot->arg = cmd->arg;
        break;
    case 0x22:
        slot->arg = cmd->arg;
        break;
    case 0x23:
        break;
    case 0x24:
        /* 0x24: send level; only the effect channels 0 and 1 are allowed */
        if (cmd->arg >= 2) {
            InitCommand(cmd);
            return -1;
        }
        slot->arg = cmd->arg;
        slot->volume = cmd->volume;
        ClampVolume(slot);
        break;
    case 0x25:
        slot->handle = cmd->handle;
        /* 0x25: pan, -1 to 1 */
        if (cmd->volume != 0.0f) {
            slot->volume = cmd->volume;
            if (slot->volume > 1.0f) {
                slot->volume = 1.0f;
            } else if (slot->volume < -1.0f) {
                slot->volume = -1.0f;
            }
        }
        break;
    default:
        slot->handle = 0;
        break;
    }
    handle = slot->handle;
    /* move the write position on; from now on the sound thread sees the order */
    next = lbl_803B280C + 1;
    if (next >= 0x100) {
        next -= 0x100;
    }
    lbl_803B280C = next;
    return handle;
}
