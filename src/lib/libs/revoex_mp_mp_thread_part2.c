/* lib/libs/revoex_mp_mp_thread_part2.c  0x801F434C-0x801F44F8. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"


/* 801F434C size 0x1AC likely: thread entry / control, call structure */
#pragma use_lmw_stmw off
#define WB_R4H_MP
#include "wb/lib_r4h.h"


void MP_UpdateMemberTick(u32 aid);
void MP_ParseReceivedData(u32 aid, u16 header, u16 *data, s32 length);
void MP_ProcessAcks(u32 ackBitmap);
void MP_SyncVTSF(u16 tsf);
void MP_AddMemberLinkLevel(u32 aid, u32 level);

#define SWAP16(v) ((((v) >> 8) & 0x00FF) | (((v) << 8) & 0xFF00))

/* answer of one child to a multi-poll frame */
typedef struct WDMpAnswer {
    /* 0x0 */ u16 length;                   /* header and data; 0xFFFF = none */
    /* 0x2 */ u16 linkLevel;
    /* 0x4 */ u16 aid;
    /* 0x6 */ u16 unk6;
    /* 0x8 */ u16 header;                   /* little-endian */
    /* 0xA */ u16 data[1];
} WDMpAnswer;

typedef struct WDMpEndIndication { /* size 0xA, the answers follow */
    /* 0x0 */ u16 unk0;
    /* 0x2 */ u16 tsf;
    /* 0x4 */ u16 count;
    /* 0x6 */ u16 answerSize;
    /* 0x8 */ u16 unk8;
} WDMpEndIndication;

/* returns the children that answered */
u32 ParseMPEndIndication(WDMpEndIndication *indication, u32 length, u32 pollBitmap) {
    WDMpAnswer *answers[MP_MAX_NODES - 1] = {0};
    u32 answered = 0;
    s32 i;

    if (indication != NULL) {
        WDMpAnswer *answer;

        if (length != (u16)(indication->count * indication->answerSize + 10)) {
            return 0;
        }
        MP_SyncVTSF(indication->tsf);
        answer = (WDMpAnswer *)(indication + 1);
        for (i = 0; i < indication->count; i++) {
            if (answer->aid != 0) {
                if (answer->aid == 0 || answer->aid >= MP_MAX_NODES) {
                    break;
                }
                if (answer->length != 0xFFFF && answer->length != 0) {
                    answers[answer->aid - 1] = answer;
                    answered |= 1 << answer->aid;
                }
            }
            answer = (WDMpAnswer *)((u8 *)answer + indication->answerSize);
        }
    }
    for (i = 0; i < MP_MAX_NODES - 1; i++) {
        u8 aid = i + 1;

        if (answers[i] != NULL) {
            MP_ParseReceivedData(aid, SWAP16(answers[i]->header), answers[i]->data, answers[i]->length - 2);
            MP_AddMemberLinkLevel(aid, (u8)answers[i]->linkLevel);
            MP_UpdateMemberTick(aid);
        } else if (pollBitmap & (1 << aid)) {
            MP_AddMemberLinkLevel(aid, 0xAF);
        }
    }
    MP_ProcessAcks(answered);
    return answered;
}
