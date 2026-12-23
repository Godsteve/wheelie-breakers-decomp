/* game/menu/tune_dwhell_tune_edit_part4.c  0x800CE9B0-0x800CEA60. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

void CDwhellTuneView_DrawCardName(void *arg0, s32 arg1);
s32 CTextPaneSet_GetPane(CTextPaneSet *self, u32 arg1);
f32 CTextPane_DrawText(CTextPane *self, s32 arg1, s32 arg2, s32 arg3);

/* 800CE9B0 size 0x50 tested: draws string in pane 2 | live: text argument Sonic Chick; off: name above the slot gone */
void CDwhellTuneView_DrawCardName(void *arg0, s32 arg1) {
    if (arg1 != 0) {
        CTextPane_DrawText(CTextPaneSet_GetPane(M2C_FIELD(arg0, s32 *, 4) + 0x28, 0U), arg1, 0, -1);
    }
}

/* 800CEA00 size 0x60 tested: selects one of 5 slot panes for cursor model | live: off: frame stays on the old slot */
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
