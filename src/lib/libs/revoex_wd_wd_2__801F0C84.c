/* lib/libs/revoex_wd_wd_2__801F0C84.c: WD_ChangeBeacon. Belongs to lib/libs/revoex_wd_wd_2.c, kept apart because its declarations differ from its neighbours'. */
/* 801F0C84 size 0xA0 likely: ioctlv 0x1006 */
#include "wb/libs.h"

#define WB_R4H_MP
#include "wb/lib_r4h.h"

void *iosAllocAligned(s32 heap, u32 size, u32 align);
s32 iosFree(s32 heap, void *block);
WDWork *WDi_GetWork(void);
s32 WDi_Ioctlv(s32 command, u32 inCount, u32 outCount, IOSVector *vectors);

/* Gives the wireless driver new contents for the beacon, the packet that announces this console to nearby
 * Nintendo DS systems. Returns the result of the driver, below 0 for an error. */
s32 WD_ChangeBeacon(u16 vtsf, MPGameInfo *gameInfo) {
    typedef struct ChangeBeaconParam {
        /* 0x00 */ IOSVector vectors[2];
        /* 0x10 */ u16 vtsf;
    } ChangeBeaconParam;
    s32 result;
    ChangeBeaconParam *param = iosAllocAligned(WDi_GetWork()->heap, sizeof(ChangeBeaconParam), 0x20);

    param->vectors[0].base = &param->vtsf;
    param->vtsf = vtsf;
    param->vectors[1].base = gameInfo;
    param->vectors[0].length = sizeof(param->vtsf);
    param->vectors[1].length = sizeof(MPGameInfo);
    result = WDi_Ioctlv(WD_IOCTLV_CHANGE_BEACON, 2, 0, param->vectors);
    iosFree(WDi_GetWork()->heap, param);
    return result;
}
