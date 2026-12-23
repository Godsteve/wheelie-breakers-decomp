/* lib/libs/revoex_mp_mp_member.c  0x801F30E8-0x801F31D0. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

s32 MPDisconnectAll(void);
s32 MP_DisconnectMember(u32 aid, s32 timedOut, s32 force);
extern s32 MP_Error;
s32 MP_GetConnectedBitmap(void);
extern s32 MP_UsedFlag;
extern void *MP_Work;
s32 MPiIsEqualMacAddress(void *, M2C_UNK *);
extern M2C_UNK MPi_nullAddress;

/* 801F30E8 size 0xC4 guess: member table handling, call structure */
/* Disconnects all connected players except this console itself. Returns 0, -0xEC when the library is not
 * started, -1 after a fatal error, or the error of a disconnection. */
s32 MPDisconnectAll(void) {
    void *macAddress;
    u32 memberNo;
    u32 ownNo;
    s32 result;

    if ((s32) MP_UsedFlag == 0) {
        return -0xEC;
    }
    if ((s32) MP_Error != 0) {
        return -1;
    }
    memberNo = 0U;
    /* +0xC7E0 = number of this console, +0xC7F2 = table of network addresses, 6 bytes each */
    ownNo = M2C_FIELD(MP_Work, u32 *, 0xC7E0);
    macAddress = MP_Work + 0xC7F2;
loop_5:
    /* skip this console and empty places (address 0) */
    if ((memberNo != ownNo) && (MPiIsEqualMacAddress(macAddress, &MPi_nullAddress) == 0)) {
        result = MP_DisconnectMember(memberNo, 0, 0);
        /* a parameter error (-0xFF) is ignored */
        if ((result != -0xFF) && (result < 0)) {
            return result;
        }
    }
    memberNo += 1;
    macAddress += 6;
    /* 16 places */
    if (memberNo >= 0x10U) {
        return 0;
    }
    goto loop_5;
}

/* 801F31AC size 0x24 likely: member table handling, call structure */
s32 MP_GetConnectedBitmap(void) {
    if ((s32) MP_UsedFlag != 0) {
        return M2C_FIELD(MP_Work, s32 *, 0xC7E4);
    }
    return 0;
}
