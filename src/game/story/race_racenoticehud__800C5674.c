/* game/story/race_racenoticehud__800C5674.c: RaceNoticeHud_IsAnimEnd. Belongs to game/story/race_racenoticehud.c, kept apart because its declarations differ from its neighbours'. */
/* 800C5674 size 0x26C tested: switch 8026F034, anim end by part | live: =0: notice never ends */
#include "wb/story.h"

typedef struct Anm {
    u8 unk0[0x20];
    s32 length;                 /* 0x20 */
} Anm;
typedef struct RaceNoticeHud {
    u8 unk0[0x24];
    void *noticeModels[13];     /* 0x024 one per notice */
    void *messageModel;         /* 0x058 */
    void *messageModel2;        /* 0x05C */
    void *digitModels[6];       /* 0x060 */
    Anm *anims78[2];            /* 0x078 */
    Anm *enterAnims[2];         /* 0x080 */
    Anm *leaveAnims[2];         /* 0x088 */
    Anm *anim90;                /* 0x090 */
    Anm *anim94;                /* 0x094 */
    Anm *anim98;                /* 0x098 */
    Anm *anim9C;                /* 0x09C */
    Anm *animA0;                /* 0x0A0 */
    Anm *animA4;                /* 0x0A4 */
    Anm *animA8;                /* 0x0A8 */
    Anm *animAC;                /* 0x0AC */
    Anm *animB0;                /* 0x0B0 */
    Anm *animB4;                /* 0x0B4 */
    Anm *animB8;                /* 0x0B8 */
    Anm *messageAnims[2];       /* 0x0BC comes in, goes out */
    Anm *messageAnims2[2];      /* 0x0C4 */
    Anm *digitAnims[6][3];      /* 0x0CC comes in, goes out, digit */
    u8 unk114[8];
    s32 state11C;               /* 0x11C */
    s32 state120;               /* 0x120 */
    s32 state124;               /* 0x124 */
    s32 state128;               /* 0x128 */
    s32 state12C;               /* 0x12C */
    s32 state130;               /* 0x130 */
    s32 state134;               /* 0x134 */
    s32 state138;               /* 0x138 */
    s32 state13C;               /* 0x13C */
    s32 state140;               /* 0x140 */
    s32 state144;               /* 0x144 */
    s32 state148;               /* 0x148 */
    s32 state14C;               /* 0x14C */
    s32 messageState;           /* 0x150 1 comes in, 2 stays, 3 goes out */
    f32 messageFrames;          /* 0x154 */
} RaceNoticeHud;
void Anm_Restart(Anm *self);
void *Anm_GetObj(Anm *self);
void Anm_SetFrame(Anm *self, f32 frame);
s32 Anm_IsEnd(Anm *self);
void Model_SetAnim(void *model, void *animObj);

/* Tells whether the animation of a notice has ended. notice counts the notices, not the states of
 * RaceNoticeHud_SetState. The answer is also 1 when the notice is not shown at all. */
s32 RaceNoticeHud_IsAnimEnd(RaceNoticeHud *self, u32 notice) {
    s32 isEnd = 1;

    switch (notice) {
    /* Countdown; 13 gives the same answer. */
    case 0:
    case 13:
        switch (self->state11C) {
        case 1:
            isEnd = Anm_IsEnd(self->anims78[0]);
            break;
        }
        break;
    case 1:
        switch (self->state120) {
        case 1:
            isEnd = Anm_IsEnd(self->enterAnims[0]);
            break;
        case 3:
            isEnd = Anm_IsEnd(self->leaveAnims[0]);
            break;
        }
        break;
    /* Time is up, then VICTORY, DEFEAT, Direct Attack, Destiny Draw, Action Points, RETIRE, Wrong Way, Ranking Penalty, dark screen and red screen. */
    case 2:
        switch (self->state124) {
        case 1:
            isEnd = Anm_IsEnd(self->anim90);
            break;
        }
        break;
    case 3:
        switch (self->state128) {
        case 1:
            isEnd = Anm_IsEnd(self->anim94);
            break;
        }
        break;
    case 4:
        switch (self->state12C) {
        case 1:
            isEnd = Anm_IsEnd(self->anim98);
            break;
        }
        break;
    case 5:
        switch (self->state130) {
        case 1:
            isEnd = Anm_IsEnd(self->anim9C);
            break;
        }
        break;
    case 6:
        switch (self->state134) {
        case 1:
            isEnd = Anm_IsEnd(self->animA0);
            break;
        }
        break;
    case 7:
        switch (self->state138) {
        case 1:
            isEnd = Anm_IsEnd(self->animA4);
            break;
        }
        break;
    case 8:
        switch (self->state13C) {
        case 1:
            isEnd = Anm_IsEnd(self->animA8);
            break;
        }
        break;
    case 9:
        switch (self->state140) {
        case 1:
            isEnd = Anm_IsEnd(self->animAC);
            break;
        }
        break;
    case 10:
        switch (self->state144) {
        case 1:
            isEnd = Anm_IsEnd(self->animB0);
            break;
        }
        break;
    case 11:
        switch (self->state148) {
        case 1:
            isEnd = Anm_IsEnd(self->animB4);
            break;
        }
        break;
    case 12:
        switch (self->state14C) {
        case 1:
            isEnd = Anm_IsEnd(self->animB8);
            break;
        }
        break;
    /* The message with the time. */
    case 14:
    case 15:
        switch (self->messageState) {
        case 1:
            isEnd = Anm_IsEnd(self->messageAnims[0]);
            break;
        case 2:
            /* It stays for 300 frames. */
            isEnd = self->messageFrames >= 300.0f;
            break;
        case 3:
            isEnd = Anm_IsEnd(self->messageAnims[1]);
            break;
        }
        break;
    }
    return isEnd;
}
