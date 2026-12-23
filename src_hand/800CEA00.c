typedef struct TunePart {
    u8 unk0[0x14];
} TunePart;

typedef struct DwhellTuneView {
    u8 unk0[4];
    TunePart *parts;        /* 0x004 */
    u8 unk8[0xD4];
    TunePart *cursorPart;   /* 0x0DC */
    u8 unkE0[0x124];
    u8 cursor;              /* 0x204 */
} DwhellTuneView;

/* Puts the cursor of the Duel Runner tuning view on one of the five card slots. Slots of 5 and above are
 * ignored. */
void CDwhellTuneView_SetCursor(DwhellTuneView *self, u8 slot) {
    if (slot < 5) {
        /* The places of the slots are entries 8 to 12. */
        s32 partIndex[5] = {8, 9, 10, 11, 12};

        self->cursor = slot;
        self->cursorPart = &self->parts[partIndex[slot]];
    }
}
