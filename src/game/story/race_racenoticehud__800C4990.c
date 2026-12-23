/* game/story/race_racenoticehud__800C4990.c: RaceNoticeHud_Update. Belongs to game/story/race_racenoticehud.c, kept apart because its declarations differ from its neighbours'. */
/* 800C4990 size 0x1F4 tested: steps anims | live: off: a notice never ends */
#include "wb/story.h"

typedef struct RaceNoticeHud {
    u8 unk0[0xAC];
    void *countAnim;            /* 0x0AC */
    u8 unkB0[0x6C];
    s32 state11C;               /* 0x11C */
    s32 state120;               /* 0x120 */
    u8 unk124[0xC];
    s32 state130;               /* 0x130 */
    s32 state134;               /* 0x134 */
    s32 state138;               /* 0x138 */
    u8 unk13C[4];
    s32 countState;             /* 0x140 */
    s32 state144;               /* 0x144 */
    u8 unk148[8];
    s32 messageState;           /* 0x150 1 comes in, 2 stays, 3 goes out */
    f32 messageFrames;          /* 0x154 */
} RaceNoticeHud;
typedef struct System {
    u8 unk0;
    u8 isPaused;                /* 0x1 */
} System;
extern System *g_system;
extern void *gSoundManager;
extern const f32 lbl_803B2FA8; /* default volume, 1.0 */
void SoundManager_Play(void *self, u32 soundId, void *handle, s32 loop, s32 fadeFrames, f32 volume, f32 pitch);
s32 RaceNoticeHud_IsAnimEnd(RaceNoticeHud *self, s32 notice);
void RaceNoticeHud_SetState(RaceNoticeHud *self, s32 state);
f32 Anm_GetFrame(void *anm);

/* Runs the race notices for one frame. Notices that only play once are switched off when their animation has
 * ended, and the message with the time moves on from coming in to staying to going out. */
void RaceNoticeHud_Update(RaceNoticeHud *self) {
    /* 3-2-1 countdown. */
    if (self->state11C != 0) {
        if (RaceNoticeHud_IsAnimEnd(self, 0)) {
            self->state11C = 0;
        }
    }
    /* GOAL, while it leaves. */
    if (self->state120 == 3) {
        if (RaceNoticeHud_IsAnimEnd(self, 1)) {
            self->state120 = 0;
        }
    }
    /* Direct Attack. */
    if (self->state130 != 0) {
        if (RaceNoticeHud_IsAnimEnd(self, 5)) {
            self->state130 = 0;
        }
    }
    /* Destiny Draw. */
    if (self->state134 != 0) {
        if (RaceNoticeHud_IsAnimEnd(self, 6)) {
            self->state134 = 0;
        }
    }
    /* Action Points. */
    if (self->state138 != 0) {
        if (RaceNoticeHud_IsAnimEnd(self, 7)) {
            self->state138 = 0;
        }
    }
    /* Ranking Penalty. */
    if (self->state144 != 0) {
        if (RaceNoticeHud_IsAnimEnd(self, 10)) {
            self->state144 = 0;
        }
    }
    /* The message with the time: 1 comes in, 2 stays and counts frames, 3 goes out. */
    if (self->messageState == 1) {
        if (RaceNoticeHud_IsAnimEnd(self, 14)) {
            RaceNoticeHud_SetState(self, 28);
        }
    } else if (self->messageState == 2) {
        self->messageFrames += 1.0f;
        if (RaceNoticeHud_IsAnimEnd(self, 14)) {
            RaceNoticeHud_SetState(self, 29);
        }
    } else if (self->messageState == 3) {
        if (RaceNoticeHud_IsAnimEnd(self, 14)) {
            self->messageState = 0;
        }
    }
    /* These two fields (+140 and +AC) belong to the Wrong Way notice: play a sound at frame 30 of its animation. */
    if (self->countState == 1 && 30.0f == Anm_GetFrame(self->countAnim) && !g_system->isPaused) {
        SoundManager_Play(gSoundManager, 0x4F3, 0, 0, 0, lbl_803B2FA8, 1.0f);
    }
}
