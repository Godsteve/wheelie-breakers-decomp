typedef struct RacerEffectRecord {
    u8 unk0[2];
    s16 lastFrame; /* 0x2 */
    u8 unk4[4];
    s16 effectId[2]; /* 0x8 -1 none */
    u8 unkC[0x2C];
    s16 modelStart; /* 0x38 */
} RacerEffectRecord;
void Model_Draw(void *model, void *layer);

/* Draws the model of the racer effect, but only between its start frame and its last frame. */
void RacerEffect_DrawModel(RacerEffect *self, void *layer) {
#define RECORD ((RacerEffectRecord *) self->record)
    if (self->record != NULL && self->frame <= RECORD->lastFrame && self->model != NULL && self->frame > RECORD->modelStart) {
        Model_Draw(self->model, layer);
    }
}
