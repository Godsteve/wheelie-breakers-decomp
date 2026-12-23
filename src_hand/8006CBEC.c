/* Returns 1 when the replay has reached its last frame. */
s32 ReplayRecorder_IsAtEnd(ReplayRecorder *self) {
    return self->frame >= self->endFrame;
}
