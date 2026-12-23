/* lib/libs/revoex_wd_wd_2__801F0E40.c: WD_MpSendFrame. Belongs to lib/libs/revoex_wd_wd_2.c, kept apart because its declarations differ from its neighbours'. */
/* 801F0E40 size 0x138 likely: ioctlv 0x1008 */
#include "wb/libs.h"

#define WB_R4H_MP
#include "wb/lib_r4h.h"

void *iosAllocAligned(s32 heap, u32 size, u32 align);
s32 iosFree(s32 heap, void *block);
WDWork *WDi_GetWork(void);
s32 WDi_Ioctlv(s32 command, u32 inCount, u32 outCount, IOSVector *vectors);

/* Sends one data frame to the connected Nintendo DS systems. data and size are the contents (at most 0x202
 * bytes), frameParam says how to send it. Returns the result of the driver, below 0 for an error. */
s32 WD_MpSendFrame(const void *data, u32 size, const WDMpFrameParam *frameParam) {
    typedef struct SendFrameParam {
        /* 0x00 */ IOSVector vectors[2];
        /* 0x10 */ WDMpFrameParam frameParam;
    } SendFrameParam;
    s32 result;
    SendFrameParam *param;

    /* 0x200 bytes of data and a header of 2 bytes */
    if (size > 0x202) {
        return WD_RESULT_ILLEGAL_PARAMETER;
    }
    param = iosAllocAligned(WDi_GetWork()->heap, sizeof(SendFrameParam), 0x20);
    /* two blocks for the driver: the data and the parameters */
    param->vectors[1].base = &param->frameParam;
    param->frameParam = *frameParam;
    param->vectors[0].base = (void *)data;
    param->vectors[0].length = size;
    param->vectors[1].length = sizeof(param->frameParam);
    result = WDi_Ioctlv(WD_IOCTLV_MP_SEND_FRAME, 2, 0, param->vectors);
    iosFree(WDi_GetWork()->heap, param);
    return result;
}
