typedef struct RaceMtx { f32 m[3][4]; } RaceMtx;
typedef struct RacerMtxView { u8 unk0[0x3CC]; /* 0x3CC */ RaceMtx mtx; } RacerMtxView;

/* Returns the matrix at +0x3CC of the racer, the one the bike model is drawn with. */
RaceMtx Racer_GetMatrix3CC(RacerMtxView *self) {
    return self->mtx;
}
