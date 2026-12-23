/* Stores the situation that the condition tests look at: the racer who decides, its duel data, the riders in
 * race order, its own place, the place on the course, the distances to the riders ahead and behind, and the
 * time since the last card. */
void AIPriority_SetContext(AIPriority *self, void *racer, void *duel, void **targets, s32 targetCount, s32 rank, s32 segment, f32 coursePos, f32 distanceAhead, f32 distanceBehind, f32 framesSinceCard) {
    s32 i;

    self->unk1C = (s32)racer;
    self->unk20 = (s32)duel;
    self->targetCount = targetCount;
    self->unk48 = rank;
    self->unk4C = segment;
    self->unk50[0] = coursePos;
    self->unk50[1] = distanceAhead;
    self->unk50[2] = distanceBehind;
    self->unk50[3] = framesSinceCard;
    for (i = 0; i < targetCount; i++) {
        self->targets[i] = targets[i];
    }
}
