/* game/menu/matchup_match_up_entry_part3.c  0x80110F64-0x80111174. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"


/* 80110F64 size 0x210 tested: live test: By code: it collects the names of the used save slots into MatchUpDataGroup lists for four players; no deck is read. | was CMatchUpEntry_BuildDeckLists */
#pragma cplusplus on
extern "C" {
typedef struct MatchUpDataGroup {
    const char **names;
    s32 count;
} MatchUpDataGroup;

typedef struct EntryRecord {
    u8 isGoodData;              /* the profile of the remote was read */
    u8 isJoined;
    s8 group;                   /* chosen save data: group and place in the group */
    s8 item;
    s8 slot;
    u8 unk5[3];
    s32 pad;                    /* 0x08 */
    s32 readState;              /* 0x0C */
    const char *message;        /* 0x10 */
    union {
        void **profile;         /* first name of the first group */
        MatchUpDataGroup groups[3]; /* 0x14 remote, used slots, active slot */
    } data;
} EntryRecord;

typedef struct CMatchUpEntry {
    u8 unk0[0x254];
    s32 slotOrder[5];           /* 0x254 used save slots, the active one first */
    u8 unk268[0x30];
    EntryRecord records[4];     /* 0x298 */
} CMatchUpEntry;

typedef struct SaveSlotName {
    s32 unk0;
    char name[0x40];            /* 0x04 */
} SaveSlotName;

extern void *gGameData;
SaveSlotName *GameData_GetActiveSlot(void *self);
SaveSlotName *GameData_GetSlot(void *self, s32 slot);
s32 GameData_IsSlotUsed(void *self, s32 slot);
void *operator_new_array(u32 size, s32 heap);
void *memset(void *dst, s32 value, u32 size);
void *memcpy(void *dst, const void *src, u32 size);

/* Builds the lists of save data that each player can choose from. Group 0: Wii Remote (still empty), group 1: all used
 * save slots, the active one first, group 2: the active slot alone. */
void CMatchUpEntry_BuildDataLists(CMatchUpEntry *self) {
    memset(self->slotOrder, -1, sizeof(self->slotOrder));
    const char *names[5];
    s32 count = 0;
    memset(names, 0, sizeof(names));

    SaveSlotName *active = GameData_GetActiveSlot(gGameData);
    for (s32 i = 0; i < 5; i++) {
        if (GameData_IsSlotUsed(gGameData, i)) {
            SaveSlotName *slot = GameData_GetSlot(gGameData, i);

            if (active == slot) {
                if (names[0] != NULL) {
                    memcpy(&names[1], &names[0], count * sizeof(names[0]));
                }
                names[0] = slot->name;
                if (self->slotOrder[0] != -1) {
                    memcpy(&self->slotOrder[1], &self->slotOrder[0], count * sizeof(s32));
                }
                self->slotOrder[0] = i;
            } else {
                names[count] = slot->name;
                self->slotOrder[count] = i;
            }
            count++;
        }
    }
    for (s32 i = 0; i < 4; i++) {
        EntryRecord *record = &self->records[i];

        for (s32 j = 0; j < 3; j++) {
            MatchUpDataGroup *group = &record->data.groups[j];

            switch (j) {
            case 0:
                group->names = (const char **)operator_new_array(sizeof(names[0]), 1);
                memset(group->names, 0, sizeof(names[0]));
                group->names[0] = NULL;
                group->count = 0;
                break;
            case 1:
                if (count > 0) {
                    group->names = (const char **)operator_new_array(count * sizeof(names[0]), 1);
                    memcpy(group->names, names, count * sizeof(names[0]));
                }
                group->count = count;
                break;
            case 2:
                group->names = (const char **)operator_new_array(sizeof(names[0]), 1);
                memset(group->names, 0, sizeof(names[0]));
                group->names[0] = GameData_GetActiveSlot(gGameData)->name;
                group->count = 1;
                break;
            }
        }
        if (record->data.groups[1].count > 0 && record->data.groups[1].names[0] == record->data.groups[2].names[0]) {
            record->data.groups[2].count = 0;
        }
    }
}
}
#pragma cplusplus reset
