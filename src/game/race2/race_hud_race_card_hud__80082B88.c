/* game/race2/race_hud_race_card_hud__80082B88.c: RaceCardHud_SetCostInfo. Belongs to game/race2/race_hud_race_card_hud.c, kept apart because its declarations differ from its neighbours'. */
/* 80082B88 size 0x2D4 tested: number/cost display of one slot, switch on type | live: off: cost numbers stay 10/12; on again: 6/9 of the new card */
#include "wb/race2.h"

#pragma cplusplus on
extern "C" {
#pragma use_lmw_stmw off
void Anm_SetFrame(Anm *anm, f32 frame);

/* RaceCardHud with the animation tables at 0x3F0 to 0x45B and the one-element notice arrays */
typedef struct CardHud {
    void *file0[6]; /* 0x0 */
    void *file18[3]; /* 0x18 */
    void *file24[1]; /* 0x24 */
    void *file28[3]; /* 0x28 */
    void *file34[3]; /* 0x34 */
    void *file40[3]; /* 0x40 */
    void *file4C[6]; /* 0x4C */
    void *file64[3]; /* 0x64 */
    void *file70; /* 0x70 */
    void *res74; /* 0x74 */
    void *res78; /* 0x78 */
    void *handModel[6]; /* 0x7C */
    void *setModel[3]; /* 0x94 */
    void *noticeModel[1]; /* 0xA0 */
    void *modelA4[3]; /* 0xA4 */
    void *modelB0[3]; /* 0xB0 */
    void *modelBC[3]; /* 0xBC */
    void *modelC8[6]; /* 0xC8 */
    void *modelE0[3]; /* 0xE0 */
    void *handOverlayModel[6]; /* 0xEC */
    void *model104[3]; /* 0x104 */
    void *model110; /* 0x110 */
    void *model114; /* 0x114 */
    Anm *handAnm[6][25]; /* 0x118 */
    Anm *setAnm[3][7]; /* 0x370 */
    Anm *noticeAnm[5]; /* 0x3C4 */
    Anm *anm3D8[3][2]; /* 0x3D8 */
    Anm *anm3F0[3][2]; /* 0x3F0 for modelB0 */
    Anm *anm408[3]; /* 0x408 for modelBC */
    Anm *anm414[6][2]; /* 0x414 for modelC8 */
    Anm *anm444[3][2]; /* 0x444 for modelE0 */
    AnmBlend *handBlend[6]; /* 0x45C */
    s32 layoutKind; /* 0x474 0 1P, 1 2P, 2 3-4P */
    s32 visible; /* 0x478 */
    s32 handState[6]; /* 0x47C */
    s32 setState[3]; /* 0x494 */
    s32 noticeState[1]; /* 0x4A0 0 none, 1 in, 2 out */
    s32 handAnmIndex[6]; /* 0x4A4 */
    u8 unk4BC[0x30];
    s32 handTimer[6]; /* 0x4EC */
    s32 handOverlayOn[6]; /* 0x504 */
    s32 unk51C[3]; /* 0x51C */
    Vec3f handPos[6]; /* 0x528 */
    Vec3f handBasePos[6]; /* 0x570 */
    Vec3f setPos[3]; /* 0x5B8 */
    Vec3f noticePos[1]; /* 0x5DC */
    Vec3f scale; /* 0x5E8 */
    Vec3f unk5F4; /* 0x5F4 */
    s32 textState; /* 0x600 */
    s32 textCard; /* 0x604 */
    s32 unk608; /* 0x608 */
    s32 unk60C; /* 0x60C */
    f32 textWait; /* 0x610 */
    f32 unk614; /* 0x614 */
    f32 textScroll; /* 0x618 */
    s32 unk61C; /* 0x61C */
    void *nameText; /* 0x620 */
    void *noticeName; /* 0x624 */
    u8 textBuf[0x200]; /* 0x628 description text built here */
    void *layout828; /* 0x828 */
    void *layout82C; /* 0x82C */
    void *layout830; /* 0x830 */
} CardHud; /* size 0x834 */
#pragma dont_inline off
#pragma inline_depth(8)
/* rewinds the four animations of the frame around a hand card */
static inline void CardHud_RewindOverlay(CardHud *self, s32 card) {
    if (self->handAnm[0][card * 25 + 21] != NULL) {
        Anm_SetFrame(self->handAnm[0][card * 25 + 21], 0.0f);
        Anm_SetFrame(self->handAnm[0][card * 25 + 22], 0.0f);
        Anm_SetFrame(self->handAnm[0][card * 25 + 23], 0.0f);
        Anm_SetFrame(self->handAnm[0][card * 25 + 24], 0.0f);
    }
}

/* shows the kind of a hand card and two numbers (0 to 12) on its frame, and a mark when 'usable' is set (the caller sets it for tuner monsters); type is 0 monster, 1 magic, 2 trap, else nothing */
void RaceCardHud_SetCostInfo(CardHud *self, s32 card, s32 type, s32 usable, s32 kind, s32 cost, s32 costOver, s32 count, s32 countOver) {
    s32 index = card * 25 + 21;
    if (self->handAnm[0][index] != NULL) {
        if (type != 0 && type != 1 && type != 2) {
            CardHud_RewindOverlay(self, card);
        } else {
            s32 kindFrame;
            s32 costFrame;
            s32 countFrame;

            usable = usable != 0;
            switch (type) {
            case 0:
                switch (kind) {
                case 0:
                case 4:
                    kindFrame = 1;
                    break;
                case 1:
                    kindFrame = 2;
                    break;
                case 2:
                    kindFrame = 3;
                    break;
                case 3:
                    kindFrame = 4;
                    break;
                default:
                    kindFrame = 0;
                    break;
                }
                break;
            case 1:
                switch (kind) {
                case 0:
                    kindFrame = 5;
                    break;
                case 1:
                    kindFrame = 6;
                    break;
                case 2:
                    kindFrame = 7;
                    break;
                case 3:
                    kindFrame = 8;
                    break;
                case 4:
                    kindFrame = 9;
                    break;
                case 5:
                    kindFrame = 10;
                    break;
                case 6:
                    kindFrame = 11;
                    break;
                default:
                    kindFrame = 0;
                    break;
                }
                break;
            case 2:
                switch (kind) {
                case 0:
                    kindFrame = 12;
                    break;
                case 1:
                    kindFrame = 13;
                    break;
                case 2:
                    kindFrame = 14;
                    break;
                case 3:
                    kindFrame = 15;
                    break;
                default:
                    kindFrame = 0;
                    break;
                }
                break;
            }
            if (cost >= 0) {
                s32 base = 1;

                if (costOver) {
                    base = 14;
                }
                costFrame = base + cost;
            } else {
                costFrame = 0;
            }
            if (count >= 0) {
                s32 base = 1;

                if (countOver) {
                    base = 14;
                }
                countFrame = base + count;
            } else {
                countFrame = 0;
            }
            Anm_SetFrame(self->handAnm[0][index], usable);
            Anm_SetFrame(self->handAnm[0][card * 25 + 22], kindFrame);
            Anm_SetFrame(self->handAnm[0][card * 25 + 23], costFrame);
            Anm_SetFrame(self->handAnm[0][card * 25 + 24], countFrame);
        }
    }
}

}
#pragma cplusplus reset
