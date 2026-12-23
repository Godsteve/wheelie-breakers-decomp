/* game/menu/tune_dwhell_edit_task__80117B38.c: CDWhellEditView_OnKey. Belongs to game/menu/tune_dwhell_edit_task.c, kept apart because its declarations differ from its neighbours'. */
/* 80117B38 size 0x214 proven: up/down/A, writes save +3a6 */
#include "wb/menu.h"

typedef struct CDWhellEditView {
    u8 unk0[0x60];
    void *scrollAnim;
    u8 unk64[0x7C];
    s32 row;                /* 0xE0: 0..3 on screen */
    u8 unkE4[0xE14];
    s32 top;                /* 0xEF8: first shown item */
    s32 itemCount;
    s32 selected;           /* 0xF00 */
    u8 unkF04[8];
    s32 index;              /* 0xF0C: item under the cursor */
    u8 unkF10[0x10];
    u8 isNew[1];            /* 0xF20 */
} CDWhellEditView;

extern u8 *gGameData;
u8 *GameData_GetActiveSlot(void *gameData);
void Anm_SetFrame(void *anm, f32 frame);

/* Handles one button of the Duel Runner design list: up, down or A. Four rows are visible. Returns the row of
 * the cursor, or -1 after A has stored the choice in the save slot. */
s32 CDWhellEditView_OnKey(CDWhellEditView *self, s32 key) {
    s32 previous = self->row;

    switch (key) {
    /* up */
    case 8:
        self->row--;
        self->index--;
        break;
    /* down */
    case 4:
        self->row++;
        self->index++;
        break;
    /* A: store the entry under the cursor in the save slot */
    case 0x800: {
        u8 *slot;
        s32 item = self->top + self->row;
        if (item >= self->itemCount) {
            item %= self->itemCount;
        }
        self->selected = item;
        slot = GameData_GetActiveSlot(gGameData);
        *(s16 *)(slot + 0x3A6) = self->selected;
        return -1;
    }
    }
    /* below the last row: scroll the list by one, or jump to the start after the last entry */
    if (self->row > 3) {
        self->row = previous;
        self->top++;
        if (self->index >= self->itemCount) {
            self->top = 0;
            self->index = 0;
            self->row = 0;
        }
    /* above the first row: scroll back, or jump to the end of the list */
    } else if (self->row < 0) {
        self->row = previous;
        self->top--;
        if (self->index < 0) {
            self->row = 3;
            self->top = self->itemCount - 4;
            self->index = self->itemCount - 1;
        }
    }
    {
        s32 item = self->index;
        /* the cursor reached a new entry: clear its "new" bit in the save slot (the shift count is 64 too small, but the CPU looks only at its low 6 bits) */
        if (self->isNew[item]) {
            /* the bits of the Duel Runners start two words after those of the characters */
            s32 word = item / 32 + 2;
            ((s32 *)(GameData_GetActiveSlot(gGameData) + 0x9CC))[word] &= ~(1 << (item - word * 32));
            /* the save data was changed; this flag is cleared again when saving starts */
            gGameData[0x7B35] = 1;
        }
    }
    {
        s32 index = self->index;
        s32 count = self->itemCount;
        /* place the scroll bar: frame 0 is the top and frame 99 the bottom of the list */
        if (index == 0 || count == 0) {
            Anm_SetFrame(self->scrollAnim, 0.0f);
        } else {
            Anm_SetFrame(self->scrollAnim, 99.0f * ((f32)index / (f32)(count - 1)));
        }
    }
    return self->row;
}
