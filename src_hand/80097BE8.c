typedef struct Mtx34 { f32 m[3][4]; } Mtx34;
typedef struct RacerMtx {
    u8 unk0[0x39C];
    Mtx34 headingMtx; /* 0x39C */
} RacerMtx;

/* Returns a copy of the matrix with the racer's position and heading. */
Mtx34 Racer_GetHeadingMtx(RacerMtx *self) {
    return self->headingMtx;
}
