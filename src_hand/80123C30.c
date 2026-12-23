void OptionSummonCameraView_SetItemState(void *self, s32 item, s32 state);

typedef struct OptionSummonCameraView {
    u8 unk0[0xA8];
    s32 cursor;
} OptionSummonCameraView;

/* Changes the look of the item under the cursor: focus 0 is under the cursor, 1 normal, 2 chosen. */
void OptionSummonCameraView_SetFocus(OptionSummonCameraView *self, s32 focus) {
    if (focus == 0) {
        OptionSummonCameraView_SetItemState(self, self->cursor, 0);
    } else if (focus == 1) {
        OptionSummonCameraView_SetItemState(self, self->cursor, 1);
    } else if (focus == 2) {
        OptionSummonCameraView_SetItemState(self, self->cursor, 2);
    }
}
