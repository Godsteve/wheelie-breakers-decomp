/* MonsterActionRecord with the visual part filled in */
typedef struct ActionRecord {
    u8 unk0[0x4];
    s16 lastFrame; /* 0x4 */
    s16 hitFrame[10]; /* 0x6 */
    s16 cancelFrame; /* 0x1A */
    u8 unk1C[0x84];
    s16 effectIndex[2]; /* 0xA0 -1 none */
    s16 effectStart[2]; /* 0xA4 */
    u8 unkA8[0x48];
    s16 modelIndex; /* 0xF0 -1 none */
    s16 unkF2; /* 0xF2 */
    s16 modelStart; /* 0xF4 */
    u8 unkF6[0x12];
    s16 fadeInStart; /* 0x108 -1 none */
    s16 fadeInFrames; /* 0x10A */
    s16 fadeOutStart; /* 0x10C -1 none */
    s16 fadeOutFrames; /* 0x10E */
    u32 flags; /* 0x110 */
} ActionRecord; /* size 0x114 */
void Model_DrawMtx(void *model, void *layer, void *mtx, void *scaleVec);

/* Draws the model of the action, but only between its start frame and the last frame of the action. */
void MonsterAction_DrawModel(MonsterAction *self, void *layer) {
    if (self->record != NULL && self->frame <= self->record->lastFrame && self->model != NULL && self->frame > ((ActionRecord *) self->record)->modelStart) {
        Model_DrawMtx(self->model, layer, self->mtx, 0);
    }
}
