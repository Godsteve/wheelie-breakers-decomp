/* game/story/race_racenoticehud__800C58E0.c: RaceNoticeHud_SetTime. Belongs to game/story/race_racenoticehud.c, kept apart because its declarations differ from its neighbours'. */
/* 800C58E0 size 0x2D4 tested: clamps to 360000 frames, splits by 3600 and 60 into minutes, seconds and hundredths for the digit models | live: called with 12:34.56: that time is shown */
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
f64 floor(f64 x);
#define MAX_FRAMES 360000.0f /* 100 minutes at 60 frames per second */

/* Shows a race time as minutes, seconds and hundredths. */
void RaceNoticeHud_SetTime(RaceNoticeHud *self, f32 frames) {
    s32 minutes;
    s32 seconds;
    s32 hundredths;

    if (frames > MAX_FRAMES) {
        frames = MAX_FRAMES;
    } else if (frames < 0.0f) {
        frames = 0.0f;
    }
    if (frames < MAX_FRAMES) {
        minutes = (f32)floor(frames / 3600.0f);
        frames -= 3600.0f * minutes;
        seconds = (f32)floor(frames / 60.0f);
        frames -= 60.0f * seconds;
        hundredths = (f32)floor(100.0f * (frames / 60.0f));
    } else {
        minutes = 99;
        seconds = 59;
        hundredths = 99;
    }
    Anm_SetFrame(self->digitAnims[0][2], minutes / 10);
    Model_SetAnim(self->digitModels[0], Anm_GetObj(self->digitAnims[0][2]));
    Anm_SetFrame(self->digitAnims[1][2], minutes % 10);
    Model_SetAnim(self->digitModels[1], Anm_GetObj(self->digitAnims[1][2]));
    Anm_SetFrame(self->digitAnims[2][2], seconds / 10);
    Model_SetAnim(self->digitModels[2], Anm_GetObj(self->digitAnims[2][2]));
    Anm_SetFrame(self->digitAnims[3][2], seconds % 10);
    Model_SetAnim(self->digitModels[3], Anm_GetObj(self->digitAnims[3][2]));
    Anm_SetFrame(self->digitAnims[4][2], hundredths / 10);
    Model_SetAnim(self->digitModels[4], Anm_GetObj(self->digitAnims[4][2]));
    Anm_SetFrame(self->digitAnims[5][2], hundredths % 10);
    Model_SetAnim(self->digitModels[5], Anm_GetObj(self->digitAnims[5][2]));
}
