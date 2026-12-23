typedef struct RaceMonsterView { u8 unk0[0x140]; Mtx34f worldMtx; } RaceMonsterView;

/* Returns the world matrix of the monster. */
Mtx34f RaceMonster_GetMtx(RaceMonsterView *self) {
    return self->worldMtx;
}
