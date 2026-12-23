s32 Random_Get(void);
void RacerDuel_RemoveSetCard(RacerDuel *self, s32 slot, s32 reason);
s32 RaceVoice_Request(void *telop, s16 racerIndex, s16 voice, u8 front);

/* Destroys count random set traps. Returns 1 when at least one was chosen. silent uses reason 2 (returned) and
 * not 1 (destroyed). Traps protected by duel flag 0x200000 stay in place. */
s32 RacerDuel_DestroyRandomTrap(RacerDuel *self, s32 count, s32 silent) {
    s32 slots[3];
    s32 result = 0;
    s32 n;

    for (n = 0; n < count; n++) {
        /* Collect the traps that are not already leaving. */
        s32 slotCount = 0;
        s32 *out = slots;
        s32 setCount = self->setCount;
        s32 i;

        for (i = 0; i < setCount; i++) {
            if (self->setState[i] != 2 && self->setState[i] != 3 && self->setState[i] != 4) {
                *out++ = i;
                slotCount++;
            }
        }
        if (slotCount > 0) {
            /* Pick one of them. */
            s32 pick = Random_Get() % slotCount;

            if (silent) {
                RacerDuel_RemoveSetCard(self, slots[pick], 2);
            } else {
                RacerDuel_RemoveSetCard(self, slots[pick], 1);
            }
            result = 1;
        }
    }
    if (result && self->raceManager->soundEnabled && self->racer->soundEnabled) {
        /* Voice kind 0x12 = 18: set card destroyed. */
        RaceVoice_Request(self->telop, self->racerIndex, 0x12, 0);
    }
    return result;
}
