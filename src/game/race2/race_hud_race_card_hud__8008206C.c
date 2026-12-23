/* game/race2/race_hud_race_card_hud__8008206C.c: RaceCardHud_Update. Belongs to game/race2/race_hud_race_card_hud.c, kept apart because its declarations differ from its neighbours'. */
/* 8008206C size 0x1FC proven: per-frame states and text scroll */
#include "wb/race2.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#define WB_VEC3_REVERSED
#include "wb/vec_r3e.h"
extern "C" {
s32 Anm_IsEnd(Anm *self);

/* RaceCardHud from 0x47C on; the vectors are nw4r VEC3 */
struct CardHud {
    u8 unk0[0x3C4];
    Anm *noticeAnm[5]; /* 0x3C4 */
    u8 unk3D8[0xA4];
    s32 handState[6]; /* 0x47C 14 moves to the place at the left */
    s32 setState[3]; /* 0x494 */
    s32 noticeState[1]; /* 0x4A0 0 none, 1 in, 2 out */
    u8 unk4A4[0x48];
    s32 handTimer[6]; /* 0x4EC */
    u8 unk504[0x24];
    VEC3 handPos[6]; /* 0x528 */
    VEC3 handBasePos[6]; /* 0x570 */
    u8 unk5B8[0x3C];
    VEC3 handStep; /* 0x5F4 movement in one frame */
    s32 textState; /* 0x600 1 waits, 2 scrolls */
    s32 textCard; /* 0x604 */
    u8 unk608[8];
    f32 textWait; /* 0x610 */
    f32 textOverflow; /* 0x614 length that does not fit */
    f32 textScroll; /* 0x618 */
    s32 textScrollEnd; /* 0x61C */
};

static inline s32 CardHud_IsNoticeEnd(CardHud *self, const s32 &i) {
    s32 isEnd = 0;
    switch (self->noticeState[i]) {
    case 0:
        isEnd = 1;
        break;
    case 1:
        isEnd = Anm_IsEnd(self->noticeAnm[1]);
        break;
    case 2:
        isEnd = Anm_IsEnd(self->noticeAnm[3]);
        break;
    }
    return isEnd;
}

/* One frame of the card display: moves the hand cards, ends the notice and scrolls the description. */
void RaceCardHud_Update(CardHud *self) {
    for (s32 i = 0; i < 6; i++) {
        if (self->handState[i] == 14) {
            if (--self->handTimer[i] <= 0) {
                self->handPos[i] = self->handBasePos[i];
            } else {
                self->handPos[i] -= self->handStep;
            }
        }
    }
    for (s32 i = 0; i < 1; i++) {
        if (self->noticeState[i] == 2 && CardHud_IsNoticeEnd(self, i)) {
            self->noticeState[i] = 0;
        }
    }
    switch (self->textState) {
    case 1:
        if (self->textWait <= 0.0f) {
            if (self->textOverflow > 0.0f) {
                self->textState = 2;
            }
        } else {
            self->textWait -= 1.0f;
        }
        break;
    case 2:
        if (self->textScrollEnd == 0) {
            f32 speed = -2.0f; self->textScroll += speed;
        } else {
            self->textScrollEnd = 0;
            self->textScroll = 0.0f;
        }
        break;
    }
}
}
#pragma cplusplus reset
