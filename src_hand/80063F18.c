typedef struct BikeEngineRange {
    u8 unk0[0x78];
    /* 0x78 */ f32 maxRpm;
    /* 0x7C */ f32 baseMaxRpm;
    /* 0x80 */ f32 maxRpmStep;
} BikeEngineRange;

/* Sets the base of the maximum rpm and the step for each level. The level is always 0 here, so the maximum rpm
 * becomes the base value. */
void BikeEngine_SetMaxRpmRange(BikeEngineRange *self, f32 base, f32 step) {
    s32 level = 0;

    self->baseMaxRpm = base;
    self->maxRpmStep = step;
    self->maxRpm = self->baseMaxRpm + self->maxRpmStep * level;
}
