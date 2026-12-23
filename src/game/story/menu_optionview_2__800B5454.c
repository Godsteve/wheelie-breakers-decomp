/* game/story/menu_optionview_2__800B5454.c: OptionEditView_UpdateNewMarks. Belongs to game/story/menu_optionview_2.c, kept apart because its declarations differ from its neighbours'. */
/* 800B5454 size 0x2B8 tested: reads profile bits +9CC and sets the new flags | live: off/on on the options screen */
#include "wb/story.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
extern "C" {
typedef struct OptionEditView {
    u8 unk0[0x270];
    u8 isNew[2];                /* 0x270 for the last two buttons: something in it was not looked at yet */
} OptionEditView;
typedef struct SaveSlot {
    u8 unk0[0x9CC];
    u32 newFlags[2][2];         /* 0x9CC one bit per entry that is new */
} SaveSlot;
extern void *gGameData;
SaveSlot *GameData_GetActiveSlot(void *self);
void *memset(void *dst, s32 value, u32 size);

static inline s32 Slot_IsNew(SaveSlot *slot, s32 group, s32 bit) {
    return ((u32 *)slot->newFlags)[bit / 32 + group * 2] & (1 << (bit - bit / 32 * 32));
}

static inline s32 Slot_IsNewInLast(SaveSlot *slot, s32 bit) {
    s32 word = bit / 32 + 2;
    u32 mask = 1 << (bit - word * 32);
    return ((u32 *)slot->newFlags)[word] & mask;
}

/* Finds out which buttons need the mark for new entries. */
void OptionEditView_UpdateNewMarks(OptionEditView *self) {
    SaveSlot *slot = GameData_GetActiveSlot(gGameData);

    memset(self->isNew, 0, sizeof(self->isNew));
    for (s32 i = 0; i < 45; i++) {
        if (Slot_IsNew(slot, 0, i)) {
            self->isNew[0] = 1;
            break;
        }
    }
    for (s32 i = 0; i < 45; i++) {
        if (Slot_IsNewInLast(slot, i)) {
            self->isNew[1] = 1;
            break;
        }
    }
}
}
#pragma cplusplus reset
