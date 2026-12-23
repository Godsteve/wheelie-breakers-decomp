extern s16 lbl_803B11B8;
extern s16 lbl_80244558[5];
typedef struct CardMotion { u8 unk0[0x70]; u8 loop; } CardMotion;
void *MonsterInfo_FindRacerEffect(void *monsterInfo, s16 id);
void CRaceCardMotion_Stop(void *motion);
void CRaceCardMotion_SetParam(void *motion, void *param);
void CRaceCardMotion_Start(void *motion);

/* Shows a barrier effect around the racer. There are two kinds with one place each: kind 1 belongs to card
 * lbl_803B11B8, kind 2 to all others. A running one of the same kind is replaced. */
void RacerDuel_StartBarrierEffect(RacerDuel *self, s16 effectId) {
    void *param = MonsterInfo_FindRacerEffect(((void **)self->resource)[0x548 / 4], effectId);
    s32 type;
    s32 slot;
    s32 i;

    type = 2;
    if (effectId == lbl_803B11B8) {
        type = 1;
    }
    for (i = 0; i < 2; i++) {
        /* Stop the old one of this kind. */
        if (self->barrierTypes[i] == type) {
            self->barrierTypes[i] = 0;
            CRaceCardMotion_Stop(self->barrierModels[i]);
            break;
        }
    }
    slot = 0;
    for (i = 0; i < 2; i++) {
        /* Find a free place. */
        if (self->barrierTypes[i] == 0) {
            slot = i;
            break;
        }
    }
    CRaceCardMotion_Stop(self->barrierModels[slot]);
    CRaceCardMotion_SetParam(self->barrierModels[slot], param);
    CRaceCardMotion_Start(self->barrierModels[slot]);
    for (i = 0; i < 5; i++) {
        /* Five effects from this table are played in a loop. */
        if (effectId == lbl_80244558[i]) {
            ((CardMotion *)self->barrierModels[slot])->loop = 1;
            break;
        }
    }
    if (effectId == lbl_803B11B8) {
        self->barrierTypes[slot] = 1;
    } else {
        self->barrierTypes[slot] = 2;
    }
}
