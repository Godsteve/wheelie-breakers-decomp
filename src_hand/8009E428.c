typedef struct RacerEffectRecord {
    u8 unk0[2];
    s16 lastFrame; /* 0x2 */
    u8 unk4[4];
    s16 effectId[2]; /* 0x8 -1 none */
    u8 unkC[0x2C];
    s16 modelStart; /* 0x38 */
} RacerEffectRecord;

/* Returns 1 when the racer effect is over. */
s32 RacerEffect_IsEnd(RacerEffect *self) {
    return self->frame > ((RacerEffectRecord *) self->record)->lastFrame;
}
