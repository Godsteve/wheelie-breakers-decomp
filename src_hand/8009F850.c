/* Returns 1 when the whole story script has been read. */
s32 ScriptReader_IsEnd(ScriptReader *self) {
    return self->offset >= M2C_FIELD(self->header, u32 *, 8);
}
