#define WB_R4H_MP
#include "wb/lib_r4h.h"

s32 MP_SendRequest(const void *data, u32 size, u32 port, u32 destBitmap, u32 *restBitmapOut, void (*callback)(s32 result, MPIndication *indication), void *arg, s32 blocking);

/* Sends data to other players without waiting; the callback tells when it is done. destBitmap has one bit for
 * each receiver. Returns MP_RESULT_OK or an error. */
s32 MP_SetData(const void *data, u32 size, u32 destBitmap, u32 port, u32 *restBitmapOut, void (*callback)(s32 result, MPIndication *indication), void *arg) {
    return MP_SendRequest(data, size, port, destBitmap, restBitmapOut, callback, arg, 0);
}
