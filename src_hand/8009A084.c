/* Returns how visible the monster is in this frame of the action (0 to 255). The record can hold a fade in and
 * a fade out; a negative start frame switches a fade off. */
s32 MonsterAction_GetAlpha(MonsterAction *self) {
    MonsterActionRecord *record = self->record;
    s32 alpha = 0xFF;

    if (record->fadeInStart >= 0 && (s16) self->frame >= record->fadeInStart) {
        /* Fade in: from 0 up to 255. */
        s16 frame = self->frame - record->fadeInStart;
        if (frame < record->fadeInFrames) {
            alpha = 255.0f * frame / record->fadeInFrames;
        }
    }
    if (record->fadeOutStart >= 0 && (s16) self->frame >= record->fadeOutStart) {
        /* Fade out: from 255 down to 0, and it stays at 0. */
        s16 frame = self->frame - record->fadeOutStart;
        if (frame < record->fadeOutFrames) {
            alpha = 255.0f * (1.0f - (f32) frame / record->fadeOutFrames);
        } else {
            alpha = 0;
        }
    }
    return alpha;
}
