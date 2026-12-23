/* game/race2/data_game_data__8009669C.c: GameData_InitSlot. Belongs to game/race2/data_game_data.c, kept apart because its declarations differ from its neighbours'. */
/* 8009669C size 0x2B8 proven: new save defaults */
#include "wb/race2.h"

void GameData_CalcBikeParam(GameData *self, s16 *param, s16 character, s16 *partSet, u32 ownedBikes);
void *memset(void *dst, s32 value, u32 size);

/* the parts of SaveSlot that get start values here */
typedef struct NewSlot {
    s16 id; /* 0x0 */
    u8 unk2[0x42];
    s32 character; /* 0x44 */
    s16 unk48; /* 0x48 */
    u8 unk4A[0x2];
    u32 ownedBikes; /* 0x4C */
    s16 unk50; /* 0x50 */
    s16 parts[5]; /* 0x52 */
    s16 partSets[16][5]; /* 0x5C */
    s16 bikeParam[5]; /* 0xFC */
    u8 unk106[0x2];
    s16 cardCount[0x96]; /* 0x108 owned copies of each card */
    s32 unk234; /* 0x234 */
    u8 unk238[0x12C];
    s16 deck[0x1D]; /* 0x364 */
    u8 unk39E[0x2];
    s32 unk3A0; /* 0x3A0 */
    u8 unk3A4[0x4CC];
    u8 unk870; /* 0x870 */
    u8 unk871[0xB];
    s32 unk87C; /* 0x87C */
    u32 progressFlags; /* 0x880 */
    u32 cardFlags[4]; /* 0x884 */
    u8 unk894[0x8];
    s32 unk89C; /* 0x89C */
    s32 unk8A0; /* 0x8A0 */
    u8 unk8A4[0x6C];
    s16 volume[3]; /* 0x910 */
    u8 option916; /* 0x916 */
    u8 option917; /* 0x917 */
    u8 unk918[0x74];
    s16 unk98C[10]; /* 0x98C */
    s16 unk9A0; /* 0x9A0 */
    s16 unk9A2; /* 0x9A2 */
    u8 unk9A4[0xC];
    s16 unk9B0; /* 0x9B0 */
    s16 unk9B2; /* 0x9B2 */
    u8 unk9B4[0x8];
    s32 unk9BC; /* 0x9BC */
    u8 unk9C0[0x40];
} NewSlot; /* size 0xA00 */

/* Start values of a new save slot; the number of the slot is kept. */
void GameData_InitSlot(GameData *self, NewSlot *slot) {
    s16 id = slot->id;
    s32 i;
    s32 j;

    memset(slot, 0, sizeof(NewSlot));
    slot->id = id;
    slot->option916 = 1;
    slot->option917 = 1;
    slot->unk870 = 1;
    slot->character = 0;
    slot->bikeParam[0] = 4;
    slot->bikeParam[1] = 4;
    slot->bikeParam[2] = 4;
    slot->bikeParam[3] = 0;
    slot->bikeParam[4] = 1;
    for (i = 0; i < 16; i++) {
        for (j = 0; j < 5; j++) {
            slot->partSets[i][j] = -1;
        }
    }
    slot->unk9BC = 1;
    slot->unk3A0 = 1;
    slot->ownedBikes = 1;
    slot->unk48 = 1;
    slot->unk8A0 = 0xA278;
    slot->unk89C = 30;
    slot->cardCount[0] = 1;
    slot->cardCount[1] = 2;
    slot->cardCount[42] = 1;
    slot->cardCount[43] = 1;
    slot->cardCount[44] = 3;
    slot->cardCount[49] = 1;
    slot->cardCount[67] = 2;
    slot->cardCount[105] = 1;
    slot->cardCount[113] = 3;
    slot->unk234 = 9;
    slot->deck[0] = 17;
    slot->deck[26] = 15;
    slot->deck[27] = -1;
    slot->deck[28] = -1;
    slot->deck[1] = 1;
    slot->deck[2] = 2;
    slot->deck[3] = 2;
    slot->deck[4] = 43;
    slot->deck[5] = 44;
    slot->deck[6] = 45;
    slot->deck[7] = 45;
    slot->deck[8] = 45;
    slot->deck[9] = 50;
    slot->deck[10] = 68;
    slot->deck[11] = 68;
    slot->deck[12] = 106;
    slot->deck[13] = 114;
    slot->deck[14] = 114;
    slot->deck[15] = 114;
    slot->unk9B0 = 15;
    slot->unk9B2 = 15;
    for (i = 0; i < 5; i++) {
        slot->parts[i] = -1;
    }
    GameData_CalcBikeParam(self, slot->bikeParam, 0, slot->parts, 1);
    slot->unk50 = slot->bikeParam[4];
    slot->cardFlags[0] |= 0x6;
    slot->cardFlags[1] |= 0x3800;
    slot->cardFlags[1] |= 0x40000;
    slot->cardFlags[2] |= 0x10;
    slot->cardFlags[3] |= 0x400;
    slot->cardFlags[3] |= 0x40000;
    for (i = 0; i < 3; i++) {
        slot->volume[i] = 8;
    }
    for (i = 0; i < 10; i++) {
        slot->unk98C[i] = 0;
    }
    slot->unk9A0 = 0;
    slot->unk9A2 = 0;
    slot->unk87C = 0;
}
