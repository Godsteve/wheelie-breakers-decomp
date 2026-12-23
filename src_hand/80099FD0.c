/* Returns 1 when the current frame is one of the up to 10 frames in which the attack hits. */
s32 MonsterAction_IsHitFrame(MonsterAction *self) {
    s32 i;

    for (i = 0; i < 10; i++) {
        if (self->frame == self->record->hitFrame[i]) {
            return 1;
        }
    }
    return 0;
}
