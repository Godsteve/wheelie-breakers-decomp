/* Stores the input of one pad for the current frame. */
void ReplayRecorder_RecordInput(ReplayRecorder *self, s32 padNo, InputRecord *input) {
    InputRecord *record = &self->records[padNo][self->frame];

    record->steer = input->steer;
    record->unk1[0] = input->unk1[0];
    record->buttons = input->buttons;
}
