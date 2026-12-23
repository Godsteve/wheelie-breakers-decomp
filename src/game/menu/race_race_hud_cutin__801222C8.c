/* game/menu/race_race_hud_cutin__801222C8.c: RaceCutinHud_StepCharacter. Belongs to game/menu/race_race_hud_cutin.c, kept apart because its declarations differ from its neighbours'. */
/* 801222C8 size 0x98 proven: steps anim, non-zero when it ended */
#include "wb/menu.h"

s32 Anm_IsEnd(void *arg0);
typedef struct RaceCutinHud {
    u8 unk0[0x24];
    void *characterModels[6];
    void *characterAnims[10];   /* 0x3C */
    u8 unk64[0xC];
    s32 characterState[2];        /* 0x70 */
} RaceCutinHud;

/* Tells whether the present animation of a character cut-in has ended. Without a model it counts as ended. */
s32 RaceCutinHud_StepCharacter(RaceCutinHud *self, s32 side) {
    s32 ended = 1;

    if ((s32)self->characterModels[side] != 0) {
        switch (self->characterState[side]) {
        /* coming in */
        case 1:
        case 3:
            ended = Anm_IsEnd(self->characterAnims[side * 5]);
            break;
        /* going out */
        case 2:
            ended = Anm_IsEnd(self->characterAnims[side * 5 + 2]);
            break;
        }
    }
    return ended;
}
