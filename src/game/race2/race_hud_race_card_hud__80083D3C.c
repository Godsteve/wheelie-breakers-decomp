/* game/race2/race_hud_race_card_hud__80083D3C.c: RaceCardHud_SetSetCardState. Belongs to game/race2/race_hud_race_card_hud.c, kept apart because its declarations differ from its neighbours'. */
/* 80083D3C size 0x5A8 proven: state switch (jump table 802686EC) */
#include "wb/race2.h"

#pragma use_lmw_stmw off
void *Anm_GetObj(Anm *anm);
void Anm_SetFrame(Anm *anm, f32 frame);
void Anm_Restart(Anm *anm);
void Model_SetAnim(void *model, void *anmObj);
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
/* play from the start, or show the last frame of, one animation of a set card or of its extra models */
static inline void CardHud_PlaySetAnm(CardHud *self, s32 card, s32 anm) {
    s32 index = card * 7 + anm;

    if (self->setAnm[0][index] != NULL) {
        Anm_Restart(self->setAnm[0][index]);
        Model_SetAnim(self->setModel[card], Anm_GetObj(self->setAnm[0][index]));
    }
}

static inline void CardHud_EndSetAnm(CardHud *self, s32 card, s32 anm) {
    s32 index = card * 7 + anm;

    if (self->setAnm[0][index] != NULL) {
        Anm_SetFrame(self->setAnm[0][index], self->setAnm[0][index]->maxFrame - 1);
        Model_SetAnim(self->setModel[card], Anm_GetObj(self->setAnm[0][index]));
    }
}

static inline void CardHud_PlayAnmA4(CardHud *self, s32 card, s32 anm) {
    s32 index = card * 2 + anm;

    if (self->anm3D8[0][index] != NULL) {
        Anm_Restart(self->anm3D8[0][index]);
        Model_SetAnim(self->modelA4[card], Anm_GetObj(self->anm3D8[0][index]));
    }
}

static inline void CardHud_PlayAnmB0(CardHud *self, s32 card, s32 anm) {
    s32 index = card * 2 + anm;

    if (self->anm3F0[0][index] != NULL) {
        Anm_Restart(self->anm3F0[0][index]);
        Model_SetAnim(self->modelB0[card], Anm_GetObj(self->anm3F0[0][index]));
    }
}

static inline void CardHud_PlayAnmE0(CardHud *self, s32 card, s32 anm) {
    s32 index = card * 2 + anm;

    if (self->anm444[0][index] != NULL) {
        Anm_Restart(self->anm444[0][index]);
        Model_SetAnim(self->modelE0[card], Anm_GetObj(self->anm444[0][index]));
    }
}

/* Sets the state of one set card and starts the animations that belong to it. An unknown state hides the card
 * (state 0). */
void RaceCardHud_SetSetCardState(CardHud *self, s32 card, s32 state) {
    switch (state) {
    /* States 1 to 3 each play a pair of the card's own animations. */
    case 1:
        self->setState[card] = 1;
        CardHud_PlaySetAnm(self, card, 0);
        CardHud_PlaySetAnm(self, card, 1);
        break;
    case 2:
        self->setState[card] = 2;
        CardHud_PlaySetAnm(self, card, 2);
        CardHud_PlaySetAnm(self, card, 3);
        break;
    case 3:
        self->setState[card] = 3;
        CardHud_PlaySetAnm(self, card, 4);
        CardHud_PlaySetAnm(self, card, 5);
        break;
    /* 4 to 6 jump to the end of animations 2 and 3 and then play an effect on another model. */
    case 4:
        self->setState[card] = 4;
        CardHud_EndSetAnm(self, card, 2);
        CardHud_EndSetAnm(self, card, 3);
        CardHud_PlayAnmA4(self, card, 0);
        CardHud_PlayAnmA4(self, card, 1);
        break;
    case 5:
        self->setState[card] = 5;
        CardHud_EndSetAnm(self, card, 2);
        CardHud_EndSetAnm(self, card, 3);
        CardHud_PlayAnmB0(self, card, 0);
        CardHud_PlayAnmB0(self, card, 1);
        break;
    case 6:
        self->setState[card] = 6;
        CardHud_EndSetAnm(self, card, 2);
        CardHud_EndSetAnm(self, card, 3);
        if (self->anm408[card] != NULL) {
            Anm_Restart(self->anm408[card]);
            Model_SetAnim(self->modelBC[card], Anm_GetObj(self->anm408[card]));
        }
        break;
    /* Effect on a further model, which is drawn instead of the card. */
    case 7:
        self->setState[card] = 7;
        CardHud_PlayAnmE0(self, card, 0);
        CardHud_PlayAnmE0(self, card, 1);
        break;
    default:
        self->setState[card] = 0;
        break;
    }
}
