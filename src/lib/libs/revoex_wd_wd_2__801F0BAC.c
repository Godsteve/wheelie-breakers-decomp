/* lib/libs/revoex_wd_wd_2__801F0BAC.c: WD_SetConfig. Belongs to lib/libs/revoex_wd_wd_2.c, kept apart because its declarations differ from its neighbours'. */
/* 801F0BAC size 0xD8 likely: ioctlv 0x1004 */
#include "wb/libs.h"

#define WB_R4H_MP
#include "wb/lib_r4h.h"

void *iosAllocAligned(s32 heap, u32 size, u32 align);
s32 iosFree(s32 heap, void *block);
WDWork *WDi_GetWork(void);
s32 WDi_Ioctlv(s32 command, u32 inCount, u32 outCount, IOSVector *vectors);

/* Sends new settings to the wireless driver of the Wii. flags is handed on with them; it probably says which
 * settings count. Returns the result of the driver, below 0 for an error. */
s32 WD_SetConfig(const WDConfig *config, u64 flags) {
    typedef struct SetConfigParam {
        /* 0x000 */ IOSVector vectors[2];
        /* 0x010 */ WDConfig config;
        /* 0x190 */ u64 flags;
    } SetConfigParam;
    s32 result;
    SetConfigParam *param = iosAllocAligned(WDi_GetWork()->heap, sizeof(SetConfigParam), 0x20);

    /* the driver reads two blocks: the settings and the flags; both are copied to aligned memory first */
    param->vectors[0].base = &param->config;
    param->vectors[1].base = &param->flags;
    param->config = *config;
    param->flags = flags;
    param->vectors[0].length = sizeof(param->config);
    param->vectors[1].length = sizeof(param->flags);
    result = WDi_Ioctlv(WD_IOCTLV_SET_CONFIG, 2, 0, param->vectors);
    iosFree(WDi_GetWork()->heap, param);
    return result;
}
