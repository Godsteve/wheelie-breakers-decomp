/* one entry of racers seen from the start of RaceManager */
typedef struct RacerEntryView {
    u8 unk0[0x8];
    /* 0x8 */ void *racer;
} RacerEntryView;
typedef struct RacerView {
    u8 unk0[0x438];
    /* 0x438 */ RaceVec3 velocity;
} RacerView;
typedef struct RaceVoiceView {
    u8 unk0[0x1E7];
    /* 0x1E7 */ u8 nearGoal;
} RaceVoiceView;
f32 Stage_GetCourseLength(Stage *stage);
s16 Racer_GetLap(void *racer);
u32 Racer_GetFlags(void *racer);
f32 RaceRanking_GetTotalDistance(RaceRanking *ranking, s32 racerNo);
f32 Vec3_Length(const RaceVec3 *v);

/* Finds out whether a human player is about to finish, which means less than five seconds before the goal of
 * the last lap. The voices use this. */
void RaceManager_CheckNearGoal(RaceManager *self) {
    f32 raceLength;
    RacerEntryView *entry;
    s32 nearGoal = 0;
    s32 i;
    s32 lap;
    RacerView *racer;

    raceLength = Stage_GetCourseLength(self->stage);
    /* One lap more than driven, because the total distance also counts the part before the first lap. */
    raceLength = (self->setup->lapCount + 1) * raceLength;
    for (i = 0, entry = (RacerEntryView *)self; i < self->humanCount; entry = (RacerEntryView *)((u8 *)entry + 4), i++) {
        racer = entry->racer;
        lap = Racer_GetLap(racer);
        /* Last lap, and not finished (2), down (4) or driving the wrong way (0x80). */
        if (lap == self->setup->lapCount - 1 && !(Racer_GetFlags(racer) & 0x86)) {
            f32 remaining = raceLength - RaceRanking_GetTotalDistance(self->ranking, i);
            RaceVec3 velocity = racer->velocity;
            /* Time left = distance divided by 90 % of the speed now. */
            f32 speed = 0.9f * Vec3_Length(&velocity);

            if (speed > 1.0f && remaining / speed < 5.0f) {
                nearGoal = 1;
                break;
            }
        }
    }
    ((RaceVoiceView *)self->voice)->nearGoal = nearGoal;
}
