typedef struct AILevelTune {
    s16 speed;
    s16 accel;
    s16 handling;
} AILevelTune;
typedef struct AIDifficultySet {
    u8 unk0[0x24];
    AILevelTune tune[1][8]; /* [phase][tier] */
} AIDifficultySet;

/* Changes the tuning levels of a computer racer to those of another phase and tier of the difficulty table. A
 * phase of -1 means no change to the levels. The caller stores the new phase and tier. */
void CRaceAICtrl_ApplyDifficultyTune(CRaceAICtrl *self, void *racer, s32 phase, s32 tier) {
    AILevelTune *oldTune;
    AILevelTune *newTune;

    if (self->difficultySet != NULL) {
        /* First take back what the old entry had added. */
        if (self->phase != -1 && (self->phase != phase || self->tier != tier)) {
            oldTune = &((AIDifficultySet *)self->difficultySet)->tune[self->phase][self->tier];
            Racer_AddSpeedLevel(racer, -oldTune->speed);
            Racer_AddAccelLevel(racer, -oldTune->accel);
            Racer_AddHandlingLevel(racer, -oldTune->handling);
        }
        /* Then add the values of the new entry. */
        if (phase != -1 && (self->phase != phase || self->tier != tier)) {
            newTune = &((AIDifficultySet *)self->difficultySet)->tune[phase][tier];
            Racer_AddSpeedLevel(racer, newTune->speed);
            Racer_AddAccelLevel(racer, newTune->accel);
            Racer_AddHandlingLevel(racer, newTune->handling);
        }
    }
}
