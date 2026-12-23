/* game/menu/race_race_hud_cleared__80108500.c: RaceClearedHud_Update. Belongs to game/menu/race_race_hud_cleared.c, kept apart because its declarations differ from its neighbours'. */
/* 80108500 size 0x3C proven: counter +c, then state 2 */
#include "wb/menu.h"

typedef struct RaceClearedHud {
    s32 loaded;
    s32 state; /* 0 hidden, 1 shown, 2 finished */
    void *model;
    f32 timer;
} RaceClearedHud;

/* Counts down the time of the "Cleared" picture. State 1 = shown; when the timer has run out the state becomes
 * 2 (over). */
void RaceClearedHud_Update(RaceClearedHud *self) {
    if (self->state == 1) {
        if (self->timer <= 0.0f) {
            self->state = 2;
        } else {
            self->timer -= 1.0f;
        }
    }
}
