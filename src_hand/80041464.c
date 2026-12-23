typedef struct StageRecords {
    /* 0x000 */ u8 unk0[0x8A8];
    /* 0x8A8 */ u32 bestTotalTime[1];
} StageRecords;
extern void *gGameData;
StageRecords *GameData_GetActiveSlot(void *gameData);
void RaceTimeHud_SetFastestTotal(void *self, f32 time);

/* Checks the total time against the best one so far. If it also beats the record of this course in the save
 * slot, it is stored there and shown in red. */
void RaceManager_UpdateBestTotalTime(RaceManager *self, u32 time) {
    void *timeHud;
    StageRecords *records;

    if (self->bestTotalTime == 0 || (u32)self->bestTotalTime > time) {
        self->bestTotalTime = time;
        timeHud = self->hud->part7C;
        RaceTimeHud_SetFastestTotal(timeHud, time);
        /* 0 in the save slot means that there is no record yet. */
        records = GameData_GetActiveSlot(gGameData);
        if (records->bestTotalTime[self->setup->stageNo] == 0 || (u32)self->bestTotalTime < records->bestTotalTime[self->setup->stageNo]) {
            records->bestTotalTime[self->setup->stageNo] = self->bestTotalTime;
            RaceTimeHud_SetTotalColor(timeHud, 0xFF, 0, 0, 0xFF);
            /* Remembered for the screens after the race. */
            self->newRecord = 1;
        }
    }
}
