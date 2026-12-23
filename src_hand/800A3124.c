void *memset(void *dst, s32 value, u32 size);

/* Empties a text line. */
s32 ScriptTextLine_Clear(ScriptTextLine *self) {
    self->used = 0;
    memset(self, 0, 0x1C);
    self->typing = 0;
    self->shownLength = -1;
    return 1;
}
