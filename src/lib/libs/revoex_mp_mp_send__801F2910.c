/* lib/libs/revoex_mp_mp_send__801F2910.c: MP_ParseReceivedData. Belongs to lib/libs/revoex_mp_mp_send.c, kept apart because its declarations differ from its neighbours'. */
/* 801F2910 size 0x204 likely: send queue handling, call structure */
#include "wb/libs.h"

#pragma use_lmw_stmw off
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#define WB_R4H_MP
#include "wb/lib_r4h.h"

extern MPWork *const MP_Work;
/* the pointer lies among the constants, but it is written at the start and at the end */
#define WORK (*(MPWork **)&MP_Work)

s32 OSDisableInterrupts(void);
s32 OSRestoreInterrupts(s32 enabled);
s32 OSSignalSemaphore(OSSemaphore *semaphore);
s32 MP_PostDataCallback(u32 port, u32 aid, void *data, u32 size, u32 sequence);

#define SWAP16(v) ((((v) >> 8) & 0x00FF) | (((v) << 8) & 0xFF00))

/* the lowest bit marks a stream that has not started */
static inline s32 IsNewSequence(u16 expected, u32 sequence) {
    if (expected & 1) {
        return 1;
    }
    return (u16)(expected - sequence * 2) >= 0x100;
}

static inline void AddWaitCounter(void) {
    s32 enabled = OSDisableInterrupts();

    MP_Work->waitCount++;
    OSRestoreInterrupts(enabled);
}

static inline void SignalWaitCounter(void) {
    s32 enabled = OSDisableInterrupts();

    if (--MP_Work->waitCount == 0 && MP_Work->waiting) {
        OSSignalSemaphore(&MP_Work->waitSemaphore);
    }
    OSRestoreInterrupts(enabled);
}

/* one frame holds several blocks: header, data, then sequence number and list of receivers when the header says so */
void MP_ParseReceivedData(u32 aid, u16 firstHeader, u16 *frame, s32 frameLength) {
    u32 port;
    s32 length;
    u32 header;
    s32 first;
    u16 *data;
    u32 ownBit;
    u32 size;
    u16 *payload;
    u32 sequence;
    s32 hasSequence;
    s32 hasDest;
    u32 destBitmap;
    s32 total;                              /* the block with its two optional numbers */

    if (frameLength == 0) {
        return;
    }
    if (frameLength & 1) {
        return;
    }
    length = frameLength;
    data = frame;
    header = firstHeader;
    ownBit = 1 << MP_Work->aid;
    first = 1;
    while (length > 0) {
        if (!first) {
            header = SWAP16(*data);
            data++;
            length -= 2;
        } else {
            first = 0;
        }
        size = (header & 0xFF) * 2;
        if (size == 0) {
            size = 0x200;
        }
        port = (header >> 8) & 0xF;
        hasDest = (header >> 12) & 1;
        hasSequence = (header >> 11) & 1;
        total = (hasDest ? 2 : 0) + (hasSequence ? 2 : 0);
        total = size + total;
        if ((u32)total > length) {
            return;
        }
        payload = data;
        data = (u16 *)((u8 *)data + size);
        length -= size;
        if (hasSequence) {
            sequence = SWAP16(*data);
            data++;
            length -= 2;
        } else {
            sequence = 0;
        }
        if (hasDest) {
            destBitmap = SWAP16(*data);
            data++;
            length -= 2;
        } else {
            destBitmap = 0xFFFF;
        }
        if (destBitmap & ownBit) {
            if (hasSequence) {
                if (!IsNewSequence(MP_Work->receiveSequence[port & 7][aid], sequence)) {
                    continue;
                }
                MP_Work->receiveSequence[port & 7][aid] = (sequence & 0x7FFF) << 1;
            }
            AddWaitCounter();
            if (MP_PostDataCallback(port, aid, payload, size, sequence)) {
                SignalWaitCounter();
            }
        }
    }
}
