/* game/menu/race_race_hud_time__800FBD58.c: RaceTimeHud_Update. Belongs to game/menu/race_race_hud_time.c, kept apart because its declarations differ from its neighbours'. */
/* 800FBD58 size 0x16C proven: fade counter +34, state +1c */
#include "wb/menu.h"

typedef struct RaceTimeHud {
    /* 0x0 */ u8 unk0_[0x1C];
    /* 0x1C */ s32 fadeState;  /* 0 hidden, 1 fade in, 2 shown, 3 fade out */
    /* 0x20 */ u32 lapColor[3];
    /* 0x2C */ u32 totalColor;
    /* 0x30 */ u8 unk30_[0x4];
    /* 0x34 */ f32 fadeFrame;
    /* 0x38 */ u32 fadeColor;  /* RGBA */
} RaceTimeHud;

f64 floor(f64 x);

/* Updates the fade of the note about a new record. States: 0 off, 1 fading in, 2 fully shown, 3 fading out. A
 * fade takes 6 frames. */
void RaceTimeHud_Update(RaceTimeHud *self) {
    if (self->fadeState == 0) {
        return;
    }
    /* go to the next state when a fade is finished */
    switch (self->fadeState) {
    case 1:
        if (self->fadeFrame >= 6.0f) {
            self->fadeState = 2;
            self->fadeFrame = 0.0f;
        }
        break;
    case 2:
        break;
    case 3:
        if (self->fadeFrame >= 6.0f) {
            self->fadeState = 0;
            self->fadeFrame = 0.0f;
        }
        break;
    }
    switch (self->fadeState) {
    case 1:
        /* white; only the last byte (alpha) changes, 0 to 255 */
        self->fadeColor = 0xFFFFFF00 | (u8) (s32) (f32) floor(255.0f * self->fadeFrame / 6.0f);
        self->fadeFrame += 1.0f;
        break;
    case 2:
        self->fadeColor = 0xFFFFFFFF;
        break;
    case 3:
        /* the same backwards */
        self->fadeColor = 0xFFFFFF00 | (u8) (s32) (f32) floor(255.0f * (1.0f - self->fadeFrame / 6.0f));
        self->fadeFrame += 1.0f;
        break;
    }
}
