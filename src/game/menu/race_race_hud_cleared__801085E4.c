/* game/menu/race_race_hud_cleared__801085E4.c: RaceClearedHud_SetVisible. Belongs to game/menu/race_race_hud_cleared.c, kept apart because its declarations differ from its neighbours'. */
/* 801085E4 size 0x34 proven: 0 hide, 1 show with timer */
#include "wb/menu.h"

typedef struct RaceClearedHud {
    s32 loaded;
    s32 state; /* 0 hidden, 1 shown, 2 finished */
    void *model;
    f32 timer;
} RaceClearedHud;

/* Shows (1) or hides (0) the "Cleared" picture. It stays for 180 frames, which is 3 seconds. */
void RaceClearedHud_SetVisible(RaceClearedHud *self, s32 visible) {
    switch (visible) {
    case 0:
        self->state = 0;
        break;
    case 1:
        self->state = 1;
        self->timer = 180.0f;
        break;
    }
}
