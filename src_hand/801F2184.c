#define WB_R4H_MP
#include "wb/lib_r4h.h"

s32 WD_MpSendFrame(const void *data, u32 size, const WDMpFrameParam *frameParam);

#define SWAP16(v) ((((v) >> 8) & 0x00FF) | (((v) << 8) & 0xFF00))

/* Sends a frame through the wireless driver. The first 2 bytes of data are the header and change their byte
 * order. Returns 0, or the error of the driver. */
s32 MPiSendFrame(void *data, u32 size, const WDMpFrameParam *frameParam) {
    s32 result;

    *(u16 *)data = SWAP16(*(u16 *)data);        /* the driver wants the header in little-endian order */
    result = WD_MpSendFrame(data, (u16)size, frameParam);
    return result < 0 ? result : 0;
}
