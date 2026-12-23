typedef struct RaceTimeHud {
    /* 0x0 */ u8 unk0_[0x20];
    /* 0x20 */ u32 lapColor[3];
    /* 0x2C */ u32 totalColor;  /* RGBA */
} RaceTimeHud;

/* Sets the text colour of the total time. The four parts are packed as RRGGBBAA. */
void RaceTimeHud_SetTotalColor(RaceTimeHud *self, u8 r, u8 g, u8 b, u8 a) {
    self->totalColor = ((b << 8) | a) | ((r << 24) | (g << 16));
}
