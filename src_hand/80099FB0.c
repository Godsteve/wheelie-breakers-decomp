/* Returns 1 from the frame on that is given as cancelFrame in the action record. */
s32 MonsterAction_IsPastMotionStartFrame(MonsterAction *self) {
    return self->frame >= self->record->cancelFrame;
}
