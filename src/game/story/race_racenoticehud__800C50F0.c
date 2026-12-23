/* game/story/race_racenoticehud__800C50F0.c: RaceNoticeHud_SetState. Belongs to game/story/race_racenoticehud.c, kept apart because its declarations differ from its neighbours'. */
/* 800C50F0 size 0x584 tested: 31-way switch 8026EFB8, on/off for 14 parts | live: called 0..30: countdown, GOAL, TIME UP, VICTORY, DEFEAT, ... each showed its own notice */
#include "wb/story.h"

#pragma cplusplus on
extern "C" {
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
    Anm *digitAnims[18];        /* 0x0CC three per digit: comes in, goes out, digit */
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

/* Switches a race notice on or off. Even and odd numbers form pairs: one restarts the animation and shows the
 * notice, the next one hides it. GOAL (2 to 4) and the message with the time (27 to 30) have more steps. */
void RaceNoticeHud_SetState(RaceNoticeHud *self, s32 state) {
    switch (state) {
    /* Countdown 3-2-1. */
    case 0:
        self->state11C = 1;
        Anm_Restart(self->anims78[0]);
        Model_SetAnim(self->noticeModels[0], Anm_GetObj(self->anims78[0]));
        Anm_Restart(self->anims78[1]);
        Model_SetAnim(self->noticeModels[0], Anm_GetObj(self->anims78[1]));
        break;
    case 1:
        self->state11C = 0;
        break;
    /* GOAL comes in; 3 lets it leave, 4 switches it off. */
    case 2:
        self->state120 = 1;
        Anm_Restart(self->enterAnims[0]);
        Model_SetAnim(self->noticeModels[1], Anm_GetObj(self->enterAnims[0]));
        Anm_Restart(self->enterAnims[1]);
        Model_SetAnim(self->noticeModels[1], Anm_GetObj(self->enterAnims[1]));
        break;
    case 3:
        self->state120 = 3;
        Anm_Restart(self->leaveAnims[0]);
        Model_SetAnim(self->noticeModels[1], Anm_GetObj(self->leaveAnims[0]));
        Anm_Restart(self->leaveAnims[1]);
        Model_SetAnim(self->noticeModels[1], Anm_GetObj(self->leaveAnims[1]));
        break;
    case 4:
        self->state120 = 0;
        break;
    /* Time is up. */
    case 5:
        self->state124 = 1;
        Anm_Restart(self->anim90);
        Model_SetAnim(self->noticeModels[2], Anm_GetObj(self->anim90));
        break;
    case 6:
        self->state124 = 0;
        break;
    /* VICTORY. */
    case 7:
        self->state128 = 1;
        Anm_Restart(self->anim94);
        Model_SetAnim(self->noticeModels[3], Anm_GetObj(self->anim94));
        break;
    case 8:
        self->state128 = 0;
        break;
    /* DEFEAT. */
    case 9:
        self->state12C = 1;
        Anm_Restart(self->anim98);
        Model_SetAnim(self->noticeModels[4], Anm_GetObj(self->anim98));
        break;
    case 10:
        self->state12C = 0;
        break;
    /* Direct Attack. */
    case 11:
        self->state130 = 1;
        Anm_Restart(self->anim9C);
        Model_SetAnim(self->noticeModels[5], Anm_GetObj(self->anim9C));
        break;
    case 12:
        self->state130 = 0;
        break;
    /* Destiny Draw. */
    case 13:
        self->state134 = 1;
        Anm_Restart(self->animA0);
        Model_SetAnim(self->noticeModels[6], Anm_GetObj(self->animA0));
        break;
    case 14:
        self->state134 = 0;
        break;
    /* Action Points. */
    case 15:
        self->state138 = 1;
        Anm_Restart(self->animA4);
        Model_SetAnim(self->noticeModels[7], Anm_GetObj(self->animA4));
        break;
    case 16:
        self->state138 = 0;
        break;
    /* RETIRE. */
    case 17:
        self->state13C = 1;
        Anm_Restart(self->animA8);
        Model_SetAnim(self->noticeModels[8], Anm_GetObj(self->animA8));
        break;
    case 18:
        self->state13C = 0;
        break;
    /* Wrong Way. */
    case 19:
        self->state140 = 1;
        Anm_Restart(self->animAC);
        Model_SetAnim(self->noticeModels[9], Anm_GetObj(self->animAC));
        break;
    case 20:
        self->state140 = 0;
        break;
    /* Ranking Penalty. */
    case 21:
        self->state144 = 1;
        Anm_Restart(self->animB0);
        Model_SetAnim(self->noticeModels[10], Anm_GetObj(self->animB0));
        break;
    case 22:
        self->state144 = 0;
        break;
    /* Dark screen. */
    case 23:
        self->state148 = 1;
        Anm_Restart(self->animB4);
        Model_SetAnim(self->noticeModels[11], Anm_GetObj(self->animB4));
        break;
    case 24:
        self->state148 = 0;
        break;
    /* Red screen. */
    case 25:
        self->state14C = 1;
        Anm_Restart(self->animB8);
        Model_SetAnim(self->noticeModels[12], Anm_GetObj(self->animB8));
        break;
    case 26:
        self->state14C = 0;
        break;
    /* The message with the time comes in. Each digit has three animations; the first is used here. */
    case 27:
        self->messageState = 1;
        Anm_Restart(self->messageAnims[0]);
        Model_SetAnim(self->messageModel, Anm_GetObj(self->messageAnims[0]));
        Anm_Restart(self->messageAnims2[0]);
        Model_SetAnim(self->messageModel2, Anm_GetObj(self->messageAnims2[0]));
        for (s32 i = 0; i < 6; i++) {
            Anm_Restart(self->digitAnims[i * 3]);
            Model_SetAnim(self->digitModels[i], Anm_GetObj(self->digitAnims[i * 3]));
        }
        break;
    /* It stays: hold the last frame of the coming-in animations and count the frames. */
    case 28:
        self->messageState = 2;
        self->messageFrames = 0.0f;
        Anm_SetFrame(self->messageAnims[0], self->messageAnims[0]->length - 1);
        Model_SetAnim(self->messageModel, Anm_GetObj(self->messageAnims[0]));
        Anm_SetFrame(self->messageAnims2[0], self->messageAnims2[0]->length - 1);
        Model_SetAnim(self->messageModel2, Anm_GetObj(self->messageAnims2[0]));
        for (s32 i = 0; i < 6; i++) {
            Anm_SetFrame(self->digitAnims[i * 3], self->digitAnims[i * 3]->length - 1);
            Model_SetAnim(self->digitModels[i], Anm_GetObj(self->digitAnims[i * 3]));
        }
        break;
    /* It goes out, with the second animation of each part. */
    case 29:
        self->messageState = 3;
        Anm_Restart(self->messageAnims[1]);
        Model_SetAnim(self->messageModel, Anm_GetObj(self->messageAnims[1]));
        Anm_Restart(self->messageAnims2[1]);
        Model_SetAnim(self->messageModel2, Anm_GetObj(self->messageAnims2[1]));
        for (s32 i = 0; i < 6; i++) {
            s32 anim = i * 3 + 1;
            Anm_Restart(self->digitAnims[anim]);
            Model_SetAnim(self->digitModels[i], Anm_GetObj(self->digitAnims[anim]));
        }
        break;
    case 30:
        self->messageState = 0;
        break;
    }
}
}
#pragma cplusplus reset
