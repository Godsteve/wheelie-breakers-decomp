/* Returns 1 when the task has been killed (state 9 or 10) and is about to be deleted. */
s32 CLwTask_IsDead(CLwTask *self) {
    return (u32)(self->state - 9) <= 1;
}
