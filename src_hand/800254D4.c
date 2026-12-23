/* Returns 0 when the model was not found by its name (flag 0x10000000). */
s32 Model_IsValid(Model *self) {
    return !(self->flags & 0x10000000);
}
