/* Returns 1 when the action is over. */
s32 MonsterAction_IsEnd(MonsterAction *self) {
    return self->frame > self->record->lastFrame;
}
