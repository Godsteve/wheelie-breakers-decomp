/* game/story/race_racemonsterhud__800BC04C.c: RaceMonsterHud_Reset. Belongs to game/story/race_racemonsterhud.c, kept apart because its declarations differ from its neighbours'. */
/* 800BC04C size 0xB4 tested: initial state | live: call sets all states back to 0 */
#include "wb/story.h"

void *Anm_GetObj(void *anm);
void Anm_Restart(void *anm);
void Model_SetAnim(void *model, void *animObj);
void Anm_SetFrame(void *anm, f32 frame);
void RaceMonsterHud_SetNumber(RaceMonsterHud *self, s32 which, s32 value, s32 colour);

typedef struct MonsterHudGauge {
    u8 unk0[0x34];
    void *gaugeModel; /* 0x034 */
    u8 unk38[0x30];
    void *gaugeAnim;  /* 0x068 */
    u8 unk6C[0x40];
    s32 unkAC;        /* 0x0AC */
    s32 visible;      /* 0x0B0 */
    u8 unkB4[0x6C];
    StoryVec3 pos;    /* 0x120 */
    u8 unk12C[0xC];
    f32 gauge;        /* 0x138 */
} MonsterHudGauge;

/* Puts the display over a monster back to its starting state: hidden, both numbers 0, gauge full. */
void RaceMonsterHud_Reset(MonsterHudGauge *self) {
    s32 frame = 0;

    self->unkAC = 1;
    self->visible = 0;
    self->pos.x = self->pos.y = self->pos.z = 0.0f;
    /* Row 0 is the attack value, row 1 the defence value. */
    RaceMonsterHud_SetNumber((RaceMonsterHud *)self, 0, 0, 0);
    RaceMonsterHud_SetNumber((RaceMonsterHud *)self, 1, 0, 0);
    Anm_SetFrame(self->gaugeAnim, frame);
    Model_SetAnim(self->gaugeModel, Anm_GetObj(self->gaugeAnim));
    /* The stored value is full, although the animation was just set to frame 0. */
    self->gauge = 1.0f;
}
