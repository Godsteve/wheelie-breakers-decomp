/* game/race2/data_game_data_part7.c  0x800962B8-0x8009669C. File name and borders are suggestions; see docs/regions/race2.md. */
#include "wb/race2.h"

void GameData_AddDp(GameData *self, s32 arg1);
void GameData_ClearActiveSlot(GameData *self);
void GameData_ClearSlot(GameData *self, s32 arg1);
s32 GameData_GetActiveSlot(GameData *self);
s32 GameData_GetSlot(GameData *self, s32 arg1);
s16 GameData_GetSlotBikeCount(GameData *self, s32 arg1);
s32 GameData_GetSlotCardKindCount(GameData *self, s32 arg1);
s32 GameData_GetSlotName(GameData *self, s32 arg1);
s32 GameData_GetSlotPlayTime(GameData *self, s32 arg1);
void GameData_InitSlot(GameData *self, void *arg1);
s32 GameData_IsMinutePassed(GameData *self);
u8 GameData_IsSlotUsed(GameData *self, s32 arg1);
void GameData_SelectSlot(GameData *self, s32 slot);
void GameData_UpdatePlayTime(GameData *self);
s64 OSGetTime(void);
s32 Profile_CheckChecksum(void *self, u8 *profile);
void Profile_SetChecksum(void *self, u8 *profile);
void SoundManager_SetCategoryVolume(void *self, s32 category, s32 frames, f32 volume);
extern void *gSoundManager;

/* 800962B8 size 0xD0 proven: sets 3200 = base + n*A00, applies volumes, starts play clock */
#define OSGetTime ((u64 (*)(void))OSGetTime)
/* Makes a save slot the active one, sets the volumes stored in it and starts counting its play time from now. */
void GameData_SelectSlot(GameData *self, s32 slot) {
    s32 i;
    s32 offset;

    self->activeSlot = &self->slots[slot];
    offset = 0;
    for (i = 0; i < 3; i++, offset += 2) {
        /* At +0x910 are the volumes of effects, music and voice, 1 to 10. */
        SoundManager_SetCategoryVolume(gSoundManager, i + 3, 0, *(s16 *) ((u8 *) self->activeSlot + offset + 0x910) / 10.0f);
    }
    *(u64 *) &self->clockHi = OSGetTime();
}
#undef OSGetTime

/* 80096388 size 0x8 proven: getter 3200 */
s32 GameData_GetActiveSlot(GameData *self) {
    return (s32) self->activeSlot;
}

/* 80096390 size 0xC proven: base + n*A00 */
s32 GameData_GetSlot(GameData *self, s32 arg1) {
    return (s32) &self->slots[arg1];
}

/* 8009639C size 0xC proven: calls GameData_InitSlot on base + n*A00 */
void GameData_ClearSlot(GameData *self, s32 arg1) {
    GameData_InitSlot(self, &self->slots[arg1]);
}

/* 800963A8 size 0x8 proven: calls GameData_InitSlot on the active slot */
void GameData_ClearActiveSlot(GameData *self) {
    GameData_InitSlot(self, self->activeSlot);
}

/* 800963B0 size 0x10 proven: slot+02 */
u8 GameData_IsSlotUsed(GameData *self, s32 arg1) {
    return self->slots[arg1].used;
}

/* 800963C0 size 0x10 proven: slot+04 */
s32 GameData_GetSlotName(GameData *self, s32 arg1) {
    return (s32) self->slots[arg1].name;
}

/* 800963D0 size 0x10 tested: live test: Code: only the Profile screen uses it, prints it and treats 126 (all cards) specially. I did not repeat the live test. | was GameData_GetSlotUnk234 */
s32 GameData_GetSlotCardKindCount(GameData *self, s32 arg1) {
    return self->slots[arg1].unk234;
}

/* 800963E0 size 0x10 tested: live test: Repeated live: forced to 14, 'Duel Runners Acquired' on the Profile screen changes from 1 to 14. Another source file already calls this field bikeCount. | was GameData_GetSlotUnk48 */
s16 GameData_GetSlotBikeCount(GameData *self, s32 arg1) {
    return self->slots[arg1].unk48;
}

/* 800963F0 size 0x10 proven: slot+874 */
s32 GameData_GetSlotPlayTime(GameData *self, s32 arg1) {
    return (s32) self->slots[arg1].playTime;
}

/* 80096400 size 0x14 proven: slot+878 += n */
void GameData_AddDp(GameData *self, s32 arg1) {
    SaveSlot *temp_r3;

    temp_r3 = self->activeSlot;
    temp_r3->dp += arg1;
}

/* 80096414 size 0xB8 proven: slot+910 volumes to sound manager */
typedef struct VolumeSlot {
    u8 unk0[0x910];
    s16 volume[3]; /* 0x910: 0 to 10 */
} VolumeSlot;
typedef struct GameDataView {
    u8 unk0[0x3200];
    VolumeSlot *slot; /* 0x3200 */
} GameDataView;

extern void *gSoundManager;
void SoundManager_SetCategoryVolume(void *self, s32 category, s32 frames, f32 volume);

/* Sets the three volumes (effects, music, voice) from the save slot. They are stored as 1 to 10. */
void GameData_ApplyVolume(GameDataView *self) {
    s32 i;

    for (i = 0; i < 3; i++) {
        SoundManager_SetCategoryVolume(gSoundManager, i + 3, 0, self->slot->volume[i] / 10.0f);
    }
}

/* 800964CC size 0x64 proven: sum stored at the end of the profile */
/* Calculates the checksum of a profile (the sum of its first 0x868 bytes) and stores it behind them. */
void Profile_SetChecksum(void *self, u8 *profile) {
    s32 sum = 0;
    s32 i;

    for (i = 0; i < 0x868; i++) {
        sum += profile[i];
    }
    *(s32 *) &profile[0x868] = sum;
}

/* 80096530 size 0x70 proven: recomputes and compares sum */
/* Returns 1 when the checksum of a profile is right. */
s32 Profile_CheckChecksum(void *self, u8 *profile) {
    s32 sum = 0;
    s32 i;

    for (i = 0; i < 0x868; i++) {
        sum += profile[i];
    }
    return *(s32 *) &profile[0x868] == sum;
}

/* 800965A0 size 0x9C proven: adds elapsed seconds, cap 36EE7F */
/* Adds the time since the last call to the play time of the save slot. It stops at 999:59:59. */
void GameData_UpdatePlayTime(GameData *self) {
    s64 now = OSGetTime();

    /* 0x800000F8 holds the bus clock; a quarter of it is the number of timer ticks per second. */
    self->activeSlot->playTime += (now - *(s64 *) &self->clockHi) / (*(u32 *) 0x800000F8 / 4);
    if (self->activeSlot->playTime > 999 * 3600 + 59 * 60 + 59) {
        self->activeSlot->playTime = 999 * 3600 + 59 * 60 + 59;
    }
    *(s64 *) &self->clockHi = now;
}

/* 8009663C size 0x60 likely: elapsed seconds since 7B40 compared with 60 | live: ran only where expected */
/* Returns 1 when more than 60 seconds have passed since the play time was last counted. The menus use it to
 * decide whether saving is worth it. */
s32 GameData_IsMinutePassed(GameData *self) {
    return (u32) ((OSGetTime() - *(s64 *) &self->clockHi) / (*(u32 *) 0x800000F8 / 4)) > 60;
}
