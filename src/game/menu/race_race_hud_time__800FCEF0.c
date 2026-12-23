/* game/menu/race_race_hud_time__800FCEF0.c: RaceTimeHud_SetLapColor. Belongs to game/menu/race_race_hud_time.c, kept apart because its declarations differ from its neighbours'. */
/* 800FCEF0 size 0x20 proven: rgba colour of row a1 */
#include "wb/menu.h"

typedef struct RaceTimeHud {
    /* 0x0 */ u8 unk0_[0x20];
    /* 0x20 */ u32 lapColor[3];  /* RGBA */
    /* 0x2C */ u32 totalColor;
} RaceTimeHud;

/* Sets the text colour of one lap time. The four parts are packed as RRGGBBAA. */
void RaceTimeHud_SetLapColor(RaceTimeHud *self, s32 lap, u8 r, u8 g, u8 b, u8 a) {
    self->lapColor[lap] = ((b << 8) | a) | ((r << 24) | (g << 16));
}
