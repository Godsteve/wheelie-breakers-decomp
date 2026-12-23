/* lib/libs/sound_sdy_main__801E4C74.c: Sdy_AcceptCommands. Belongs to lib/libs/sound_sdy_main.c, kept apart because its declarations differ from its neighbours'. */
/* 801E4C74 size 0x358 likely: jump table 802A1F28, 0x26 commands */
#include "wb/libs.h"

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
void *memcpy(void *dst, const void *src, u32 size);
void DCFlushRange(void *p, u32 size);
s32 Sdy_AcceptLoadGroup(SdyCmd *cmd);
s32 Sdy_AcceptPlay(SdyCmd *cmd);
s32 Sdy_AcceptPlay3D(SdyCmd *cmd);
s32 Sdy_AcceptHold(SdyCmd *cmd);
s32 Sdy_Accept10(SdyCmd *cmd);
s32 Sdy_Accept11(SdyCmd *cmd);
s32 Sdy_AcceptStop(SdyCmd *cmd);
s32 Sdy_Accept5(SdyCmd *cmd);
s32 Sdy_Accept7(SdyCmd *cmd);
s32 Sdy_Accept8(SdyCmd *cmd);
s32 Sdy_Accept9(SdyCmd *cmd);
s32 Sdy_AcceptStopAll(SdyCmd *cmd);
s32 Sdy_AcceptB(SdyCmd *cmd);
s32 Sdy_AcceptStopCategory(SdyCmd *cmd);
s32 Sdy_AcceptSetPosition(SdyCmd *cmd);
s32 Sdy_AcceptSetListener(SdyCmd *cmd);
s32 Sdy_AcceptSetVolume(SdyCmd *cmd);
s32 Sdy_AcceptSetCategoryVolume(SdyCmd *cmd);
s32 Sdy_AcceptClearEffect(SdyCmd *cmd);
s32 Sdy_AcceptSetFxSend(SdyCmd *cmd);
s32 Sdy_AcceptSetEffectPreset(SdyCmd *cmd);
s32 Sdy_AcceptPause(SdyCmd *cmd);
s32 Sdy_Accept18(SdyCmd *cmd);
s32 Sdy_AcceptPauseAll(SdyCmd *cmd);
s32 Sdy_Accept1A(SdyCmd *cmd);
s32 Sdy_Accept1B(SdyCmd *cmd);
s32 Sdy_Accept1C(SdyCmd *cmd);
s32 Sdy_AcceptSetListenerNum(SdyCmd *cmd);
s32 Sdy_Accept1E(SdyCmd *cmd);
s32 Sdy_AcceptSetOutputMode(SdyCmd *cmd);
s32 Sdy_AcceptConnectRemoteSpeaker(SdyCmd *cmd);
s32 Sdy_AcceptDisconnectRemoteSpeaker(SdyCmd *cmd);
s32 Sdy_AcceptFade(SdyCmd *cmd);
s32 Sdy_AcceptPrepareReset(SdyCmd *cmd);
s32 Sdy_AcceptSetAuxLevel(SdyCmd *cmd);
s32 Sdy_Accept25(SdyCmd *cmd);

/* Sound thread: takes all waiting orders out of the ring and passes each to its accept function, which makes an
 * entry in the request table. For orders with a handle the slot is cleared, so that searches in the ring do not
 * find it again. */
void Sdy_AcceptCommands(void) {
    SdyCmd cmd;
    while (lbl_803B280C != lbl_803B2810) {
        /* work on a copy of the order at the read position */
        memcpy(&cmd, &Sdy_CommandRing[lbl_803B2810], sizeof(SdyCmd));
        DCFlushRange(&cmd, sizeof(SdyCmd));
        switch (cmd.type) {
        case 1:
            Sdy_AcceptLoadGroup(&cmd);
            Sdy_CommandRing[lbl_803B2810].playerNo = 0xFF;
            Sdy_CommandRing[lbl_803B2810].type = 0;
            Sdy_CommandRing[lbl_803B2810].arg = 0xFF;
            break;
        /* 2, 3, 0xF, 0x10: play or prepare a sound, plain or at a position; 0x11 starts a prepared one */
        case 2:
            Sdy_AcceptPlay(&cmd);
            Sdy_CommandRing[lbl_803B2810].handle = 0;
            Sdy_CommandRing[lbl_803B2810].type = 0;
            break;
        case 3:
            Sdy_AcceptPlay3D(&cmd);
            Sdy_CommandRing[lbl_803B2810].handle = 0;
            Sdy_CommandRing[lbl_803B2810].type = 0;
            break;
        case 0xf:
            Sdy_AcceptHold(&cmd);
            Sdy_CommandRing[lbl_803B2810].handle = 0;
            Sdy_CommandRing[lbl_803B2810].type = 0;
            break;
        case 0x10:
            Sdy_Accept10(&cmd);
            Sdy_CommandRing[lbl_803B2810].handle = 0;
            Sdy_CommandRing[lbl_803B2810].type = 0;
            break;
        case 0x11:
            Sdy_Accept11(&cmd);
            Sdy_CommandRing[lbl_803B2810].handle = 0;
            Sdy_CommandRing[lbl_803B2810].type = 0;
            break;
        /* 4: stop one sound */
        case 4:
            Sdy_AcceptStop(&cmd);
            Sdy_CommandRing[lbl_803B2810].handle = 0;
            break;
        /* 5: unload the last sound group; 7 to 9: parts of the shut-down */
        case 5:
            Sdy_Accept5(&cmd);
            break;
        case 7:
            Sdy_Accept7(&cmd);
            break;
        case 8:
            Sdy_Accept8(&cmd);
            break;
        case 9:
            Sdy_Accept9(&cmd);
            break;
        /* 0xA to 0xC: stop all sounds, those of a player, those of a category */
        case 0xa:
            Sdy_AcceptStopAll(&cmd);
            break;
        case 0xb:
            Sdy_AcceptB(&cmd);
            break;
        case 0xc:
            Sdy_AcceptStopCategory(&cmd);
            break;
        /* 0xD and 0xE: move a 3D sound, set a listener */
        case 0xd:
            Sdy_AcceptSetPosition(&cmd);
            Sdy_CommandRing[lbl_803B2810].handle = 0;
            break;
        case 0xe:
            Sdy_AcceptSetListener(&cmd);
            break;
        /* 0x12 and 0x13: volume of one sound or of a category */
        case 0x12:
            Sdy_AcceptSetVolume(&cmd);
            Sdy_CommandRing[lbl_803B2810].handle = 0;
            break;
        case 0x13:
            Sdy_AcceptSetCategoryVolume(&cmd);
            break;
        /* 0x14 to 0x16: reverb */
        case 0x14:
            Sdy_AcceptClearEffect(&cmd);
            break;
        case 0x15:
            Sdy_AcceptSetFxSend(&cmd);
            Sdy_CommandRing[lbl_803B2810].handle = 0;
            break;
        case 0x16:
            Sdy_AcceptSetEffectPreset(&cmd);
            break;
        /* 0x17 to 0x19: pause one sound, a category, or all */
        case 0x17:
            Sdy_AcceptPause(&cmd);
            Sdy_CommandRing[lbl_803B2810].handle = 0;
            break;
        case 0x18:
            Sdy_Accept18(&cmd);
            break;
        case 0x19:
            Sdy_AcceptPauseAll(&cmd);
            break;
        /* 0x1A: pitch; 0x1B and 0x1C: free sound data */
        case 0x1a:
            Sdy_Accept1A(&cmd);
            Sdy_CommandRing[lbl_803B2810].handle = 0;
            break;
        case 0x1b:
            Sdy_Accept1B(&cmd);
            break;
        case 0x1c:
            Sdy_Accept1C(&cmd);
            break;
        /* 0x1D: number of listeners; 0x1E: stop sounds by their flags; 0x1F: mono or stereo */
        case 0x1d:
            Sdy_AcceptSetListenerNum(&cmd);
            break;
        case 0x1e:
            Sdy_Accept1E(&cmd);
            break;
        case 0x1f:
            Sdy_AcceptSetOutputMode(&cmd);
            break;
        /* 0x20 and 0x21: speaker of a Wii Remote on and off */
        case 0x20:
            Sdy_AcceptConnectRemoteSpeaker(&cmd);
            break;
        case 0x21:
            Sdy_AcceptDisconnectRemoteSpeaker(&cmd);
            break;
        /* 0x22: pause for the HOME menu; 0x23: prepare a console reset; 0x24: send levels; 0x25: pan */
        case 0x22:
            Sdy_AcceptFade(&cmd);
            break;
        case 0x23:
            Sdy_AcceptPrepareReset(&cmd);
            break;
        case 0x24:
            Sdy_AcceptSetAuxLevel(&cmd);
            break;
        case 0x25:
            Sdy_Accept25(&cmd);
            Sdy_CommandRing[lbl_803B2810].handle = 0;
            break;
        }
        /* next slot; the ring has 256 of them */
        lbl_803B2810++;
        if (lbl_803B2810 >= 0x100) {
            lbl_803B2810 -= 0x100;
        }
    }
}
