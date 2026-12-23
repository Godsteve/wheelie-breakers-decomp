/* game/race2/race_hud_race_card_hud__80082E5C.c: RaceCardHud_SetHandCardState. Belongs to game/race2/race_hud_race_card_hud.c, kept apart because its declarations differ from its neighbours'. */
/* 80082E5C size 0xCD0 proven: state switch (jump table 802686A4) */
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
void RaceCardHud_ShiftHandCard(CardHud *self, s32 card, s32 from);

#pragma dont_inline off
#pragma inline_depth(8)
/* rewinds the four animations of the frame around a hand card */
static inline void CardHud_RewindOverlay(CardHud *self, u32 card) {
    if (self->handAnm[0][card * 25 + 21] != NULL) {
        Anm_SetFrame(self->handAnm[0][card * 25 + 21], 0.0f);
        Anm_SetFrame(self->handAnm[0][card * 25 + 22], 0.0f);
        Anm_SetFrame(self->handAnm[0][card * 25 + 23], 0.0f);
        Anm_SetFrame(self->handAnm[0][card * 25 + 24], 0.0f);
    }
}

/* plays a hand card animation from the start */
static inline void CardHud_PlayHandAnm(CardHud *self, s32 card, s32 anm) {
    s32 index = card * 25 + anm;

    if (self->handAnm[0][index] != NULL) {
        Anm_Restart(self->handAnm[0][index]);
        Model_SetAnim(self->handModel[card], Anm_GetObj(self->handAnm[0][index]));
    }
}

/* shows the last frame of a hand card animation */
static inline void CardHud_EndHandAnm(CardHud *self, s32 card, s32 anm) {
    s32 index = card * 25 + anm;

    if (self->handAnm[0][index] != NULL) {
        Anm_SetFrame(self->handAnm[0][index], self->handAnm[0][index]->maxFrame - 1);
        Model_SetAnim(self->handModel[card], Anm_GetObj(self->handAnm[0][index]));
    }
}

/* the same two for the loop animation of the card, which is remembered */
static inline void CardHud_PlayLoop(CardHud *self, s32 card, s32 anm) {
    self->handAnmIndex[card] = anm;
    if (self->handAnm[0][card * 25 + anm] != NULL) {
        Anm_Restart(self->handAnm[0][card * 25 + anm]);
        Model_SetAnim(self->handModel[card], Anm_GetObj(self->handAnm[0][card * 25 + anm]));
    }
}

static inline void CardHud_EndLoop(CardHud *self, s32 card, s32 anm) {
    self->handAnmIndex[card] = anm;
    if (self->handAnm[0][card * 25 + anm] != NULL) {
        Anm_SetFrame(self->handAnm[0][card * 25 + anm], self->handAnm[0][card * 25 + anm]->maxFrame - 1);
        Model_SetAnim(self->handModel[card], Anm_GetObj(self->handAnm[0][card * 25 + anm]));
    }
}

static inline void CardHud_PlayOverlayAnm(CardHud *self, s32 card, s32 anm) {
    s32 index = card * 2 + anm;

    if (self->anm414[0][index] != NULL) {
        Anm_Restart(self->anm414[0][index]);
        Model_SetAnim(self->modelC8[card], Anm_GetObj(self->anm414[0][index]));
    }
}

static inline void CardHud_ResetHandPos(CardHud *self, s32 card) {
    self->handPos[card].x = self->handBasePos[card].x;
    self->handPos[card].y = self->handBasePos[card].y;
    self->handPos[card].z = self->handBasePos[card].z;
}

/* Sets the state of one hand card (see the cases) and starts the animations that belong to it. The numbers
 * given to the CardHud_PlayHandAnm macro are the places in the list of 25 animations per card. An unknown state
 * hides the card (state 0). */
void RaceCardHud_SetHandCardState(CardHud *self, s32 card, s32 state) {
    s32 index;

    switch (state) {
    /* Appears: animation 0, or the last frame of animation 5 if this layout has no animation 0. */
    case 1:
        self->handState[card] = 1;
        CardHud_RewindOverlay(self, card);
        index = card * 25;
        if (self->handAnm[0][index] != NULL) {
            Anm_Restart(self->handAnm[0][index]);
            Model_SetAnim(self->handModel[card], Anm_GetObj(self->handAnm[0][index]));
        } else {
            CardHud_EndHandAnm(self, card, 5);
        }
        self->handAnmIndex[card] = 1;
        CardHud_PlayHandAnm(self, card, 1);
        CardHud_ResetHandPos(self, card);
        break;
    /* Animations 2 and 3; 3 is remembered as the current one. */
    case 2:
        self->handState[card] = 2;
        CardHud_RewindOverlay(self, card);
        CardHud_PlayHandAnm(self, card, 2);
        self->handAnmIndex[card] = 3;
        CardHud_PlayHandAnm(self, card, 3);
        CardHud_ResetHandPos(self, card);
        break;
    /* Same as state 3, but the looping animation 10 is finished first. */
    case 16:
        CardHud_EndLoop(self, card, 10);
        /* fall through */
    case 3:
        self->handState[card] = 3;
        CardHud_PlayHandAnm(self, card, 4);
        self->handPos[card].x = self->handBasePos[card].x;
        self->handPos[card].y = self->handBasePos[card].y;
        self->handPos[card].z = self->handBasePos[card].z;
        /* This card is drawn above the others. */
        self->handPos[card].y += 0.8f;
        break;
    /* Same as state 4, but the looping animation 10 is finished first. */
    case 17:
        CardHud_EndLoop(self, card, 10);
        /* fall through */
    case 4:
        self->handState[card] = 4;
        CardHud_RewindOverlay(self, card);
        CardHud_PlayHandAnm(self, card, 5);
        CardHud_ResetHandPos(self, card);
        break;
    /* Animations 7 and 8, card at its normal place. */
    case 5:
        self->handState[card] = 5;
        CardHud_RewindOverlay(self, card);
        CardHud_PlayHandAnm(self, card, 7);
        self->handAnmIndex[card] = 8;
        CardHud_PlayHandAnm(self, card, 8);
        CardHud_ResetHandPos(self, card);
        break;
    /* 6 to 9 only start a looping animation; the state itself stays the same. */
    case 6:
        CardHud_PlayLoop(self, card, 9);
        break;
    case 7:
        CardHud_PlayLoop(self, card, 10);
        break;
    case 8:
        CardHud_PlayLoop(self, card, 11);
        break;
    case 9:
        CardHud_PlayLoop(self, card, 12);
        break;
    /* 10 to 13 each play their own pair of animations. */
    case 10:
        self->handState[card] = 10;
        CardHud_RewindOverlay(self, card);
        CardHud_PlayHandAnm(self, card, 13);
        self->handAnmIndex[card] = 14;
        CardHud_PlayHandAnm(self, card, 14);
        CardHud_ResetHandPos(self, card);
        break;
    case 11:
        self->handState[card] = 11;
        CardHud_RewindOverlay(self, card);
        CardHud_PlayHandAnm(self, card, 15);
        self->handAnmIndex[card] = 16;
        CardHud_PlayHandAnm(self, card, 16);
        CardHud_ResetHandPos(self, card);
        break;
    case 12:
        self->handState[card] = 12;
        CardHud_RewindOverlay(self, card);
        CardHud_PlayHandAnm(self, card, 17);
        self->handAnmIndex[card] = 18;
        CardHud_PlayHandAnm(self, card, 18);
        CardHud_ResetHandPos(self, card);
        break;
    case 13:
        self->handState[card] = 13;
        CardHud_RewindOverlay(self, card);
        CardHud_PlayHandAnm(self, card, 19);
        self->handAnmIndex[card] = 20;
        CardHud_PlayHandAnm(self, card, 20);
        CardHud_ResetHandPos(self, card);
        break;
    /* The card starts at the place of the next card and moves to its own place. */
    case 14:
        RaceCardHud_ShiftHandCard(self, card, -1);
        break;
    /* Plays the two animations of the model that is drawn instead of the card in this state. */
    case 15:
        self->handState[card] = 15;
        CardHud_RewindOverlay(self, card);
        CardHud_PlayOverlayAnm(self, card, 0);
        CardHud_PlayOverlayAnm(self, card, 1);
        CardHud_ResetHandPos(self, card);
        break;
    default:
        self->handState[card] = 0;
        break;
    }
}
