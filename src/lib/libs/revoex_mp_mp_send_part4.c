/* lib/libs/revoex_mp_mp_send_part4.c  0x801F2E60-0x801F2F90. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"


/* 801F2E60 size 0x130 guess: send queue handling, call structure */
#pragma push
#pragma use_lmw_stmw off
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#define WB_R4H_MP
#include "wb/lib_r4h.h"


void *memcpy(void *dst, const void *src, u32 size);

#define SWAP16(v) ((((v) >> 8) & 0x00FF) | (((v) << 8) & 0xFF00))

/* header, data, sequence number and list of receivers */
static inline u32 GetBlockSize(u32 size, u32 port, u32 destBitmap) {
    return 2 + size + ((port & 8) ? 2 : 0) + ((destBitmap & 0xFFFE) != 0xFFFE ? 2 : 0);
}

/* number of bytes written, or an error if the block does not fit */
s32 AppendBlockToFrame(u16 *frame, u32 capacity, const MPSendRequest *request) {
    s32 hasSequence;
    s32 hasDest;
    const void *data = request->data;
    u32 size = request->size;
    u32 port = request->port;
    u32 destBitmap = request->destBitmap;
    u32 sequence = request->sequence;
    u32 total;
    u32 index;
    u32 position;
    u16 header;

    hasDest = (destBitmap & 0xFFFE) != 0xFFFE;
    if ((size & 1) == 1) {
        size++;
    }
    hasSequence = (port & 8) != 0;
    total = GetBlockSize(size, port, destBitmap);
    if (total > capacity) {
        return MP_RESULT_ILLEGAL_PARAMETER;
    }
    index = ((size + 1) / 2) & 0xFF;
    header = (hasDest ? 0x1000 : 0) | ((port & 0xF) << 8) | index;
    frame[0] = SWAP16(header);
    if (data != NULL) {
        memcpy(&frame[1], data, size);
    }
    position = index + 1;
    if (hasSequence) {
        frame[position++] = SWAP16(sequence);
    }
    if (hasDest) {
        frame[position] = SWAP16(destBitmap);
    }
    return total;
}
#pragma pop
