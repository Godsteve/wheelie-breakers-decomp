/* Destructor of the replay recorder. Frees the input records of the 4 pads, and the object itself when
 * freeMemory is above 0. */
void *ReplayRecorder_dtor(ReplayRecorder *self, s32 freeMemory) {
    InputRecord *record;
    ReplayRecorder *padSlot;
    s32 padNo;

    if (self != NULL) {
        padSlot = self;
        padNo = 0;
        do {
            record = padSlot->records[0];
            if (record != NULL) {
                operator_delete_array((s32) record);
                padSlot->records[0] = NULL;
            }
            padNo += 1;
            padSlot = (ReplayRecorder *)((s8 *)padSlot + 4);
        } while (padNo < 4);
        if (freeMemory > 0) {
            __dl__FPv((s32) self);
        }
    }
    return self;
}
