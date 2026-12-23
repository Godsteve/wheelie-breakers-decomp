typedef struct RaceMtx { f32 m[3][4]; } RaceMtx;
typedef struct RacerMtxView { u8 unk0[0x36C]; /* 0x36C */ RaceMtx mtx; } RacerMtxView;

/* Returns the matrix at +0x36C of the racer, the matrix of the body. */
RaceMtx Racer_GetMatrix36C(RacerMtxView *self) {
    return self->mtx;
}
