/* Returns 1 while the first ranking is moving in or being shown (states 1 and 2). */
s32 RaceResultHud_IsRankingOpen(RaceResultHud *self) {
    return (u32) (self->state - 1) <= 1;
}
