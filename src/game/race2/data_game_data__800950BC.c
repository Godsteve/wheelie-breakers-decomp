/* game/race2/data_game_data__800950BC.c: GameData_CheckUnlocks. Belongs to game/race2/data_game_data.c, kept apart because its declarations differ from its neighbours'. */
/* 800950BC size 0x104C proven: tests unlock conditions, fills 3558 list */
#include "wb/race2.h"

#include "wb/lib_r4c.h"
typedef struct CupRank {
    s16 rank[5]; /* per race, 0: won */
} CupRank;
/* SaveSlot with the fields that hold what was unlocked and what is still marked as new */
typedef struct UnlockSlot {
    u8 unk0[0x44];
    s32 character; /* 0x44 */
    s16 bikeCount; /* 0x48 owned bikes without the bikes 16 and 17 */
    u32 ownedBikes; /* 0x4C */
    u8 unk50[0xC];
    s16 partSets[0x50]; /* 0x5C */
    s16 bikeParam[5]; /* 0xFC */
    u8 unk106[0x29A];
    u32 ownedDecks; /* 0x3A0 */
    u8 unk3A4[0x4D4];
    s32 dp; /* 0x878 */
    u32 clearCount; /* 0x87C times the story was finished, cap 999 */
    u32 progressFlags; /* 0x880 */
    u32 cardFlags[6]; /* 0x884 */
    u32 openCourses; /* 0x89C */
    u32 openCharacters; /* 0x8A0 */
    u8 unk8A4[0xBC];
    CupRank cups[4]; /* 0x960 [cup][race], 0: won */
    u8 unk988[0x2];
    s16 stage; /* 0x98A */
    s16 stageResult[10]; /* 0x98C */
    u8 unk9A0[0x10];
    s16 unk9B0; /* 0x9B0 */
    s16 unk9B2; /* 0x9B2 */
    u32 newCourses; /* 0x9B4 the fields from here on mark new things */
    u32 newBikes; /* 0x9B8 */
    u32 newDecks; /* 0x9BC */
    u32 newModes; /* 0x9C0 */
    u32 newCharacters; /* 0x9C4 */
    u32 newBgms; /* 0x9C8 bits 1, 2, 4 music, bit 8 another unlock */
    u32 galleryFlags[4]; /* 0x9CC */
    u32 newCards[6]; /* 0x9DC */
} UnlockSlot;
typedef struct UnlockGameData {
    u8 unk0[0x3200];
    UnlockSlot *activeSlot; /* 0x3200 */
    u8 unk3204[0x334];
    s32 grandPrix; /* 0x3538 */
    u8 unk353C[0x18];
    s32 unlockCount; /* 0x3554 */
    s32 unlockList[0x1F]; /* 0x3558 */
    u8 unk35D4[0x4774];
    s32 wonDp; /* 0x7D48 */
} UnlockGameData;
#pragma cplusplus on
extern "C" {
s32 rand(void);
s32 GameData_IsConditionMet(UnlockGameData *self, s32 kind, s32 index);
void GameData_CalcBikeParam(UnlockGameData *self, s16 *param, s16 bike, s16 *partSet, u32 ownedBikes);

#define CONDITION_GAME_CLEAR 0x10000

#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
static inline void AddUnlock(UnlockGameData *self, s32 index) {
    self->unlockList[self->unlockCount] = index;
    self->unlockCount++;
}

/* Sets isMet when the entry's own condition holds. After a story race the result of the stage counts. */
#define TEST_CONDITION()                                                                           \
    if (byStage) {                                                                                 \
        s32 result = self->activeSlot->stageResult[self->activeSlot->stage];                       \
                                                                                                   \
        if (result == entry->condition) {                                                          \
            isMet = 1;                                                                             \
        }                                                                                          \
    } else if (GameData_IsConditionMet(self, entry->condition, entry->param)) {                    \
        isMet = 1;                                                                                 \
    }

/* Unlocks everything that belongs to one condition bit and returns how many messages there are to show. */
s32 GameData_CheckUnlocks(UnlockGameData *self, s32 byStage, u32 condition) {
    self->unlockCount = 0;
    UnlockRange clearRanges[4][3] = {
        {{184, 187}, {184, 190}, {184, 190}},
        {{184, 187}, {184, 190}, {184, 190}},
        {{184, 187}, {184, 190}, {184, 190}},
        {{184, 187}, {184, 190}, {184, 190}},
    };
    s32 bit = -1;
    s32 clearIndex = 0;
    s32 allWon = 1;
    s32 i;

    for (i = 0; i < 17; i++) {
        if ((1 << i) & condition) {
            bit = i;
            break;
        }
    }
    if (bit >= 0) {
        UnlockSlot *slot = self->activeSlot;
        s32 table = 0;
        s32 mode = 2;
        s32 first;
        s32 last;
        const UnlockEntry *entry;

        if (slot->progressFlags & CONDITION_GAME_CLEAR) {
            table = 0;
            mode = 2;
        }
        if (byStage == 0) {
            if (condition == CONDITION_GAME_CLEAR) {
                if (slot->clearCount == 0) {
                    clearIndex = 0;
                } else if (slot->clearCount == 1) {
                    clearIndex = 1;
                } else {
                    clearIndex = 2;
                }
            } else {
                s32 raceCounts[4] = {4, 5, 5, 4};
                s32 cup = self->grandPrix;

                for (i = 0; i < raceCounts[self->grandPrix]; i++) {
                    if (self->activeSlot->cups[cup].rank[i] != 0) {
                        allWon = 0;
                    }
                }
                if (allWon) {
                    mode -= 2;
                }
            }
        }
        first = sUnlockRanges[mode][bit].first;
        last = sUnlockRanges[mode][bit].last;
        if (condition == CONDITION_GAME_CLEAR) {
            first = clearRanges[mode][clearIndex].first;
            last = clearRanges[mode][clearIndex].last;
        }
        for (s32 index = first; index <= last; index++) {
            s32 isMet = 0;

            entry = &sUnlocks[table][index];
            switch (entry->kind) {
            case 0:
                TEST_CONDITION();
                if (isMet) {
                    s32 word = entry->value / 32;
                    u32 flag = 1 << (entry->value % 32);

                    if (!(self->activeSlot->cardFlags[word] & flag)) {
                        self->activeSlot->cardFlags[word] |= flag;
                        self->activeSlot->newCards[word] |= flag;
                        AddUnlock(self, index - first);
                    }
                }
                break;
            case 1:
                TEST_CONDITION();
                if (isMet) {
                    s32 bike = entry->value;
                    u32 flag = 1 << bike;

                    if (!(self->activeSlot->ownedBikes & flag)) {
                        self->activeSlot->ownedBikes |= flag;
                        self->activeSlot->newBikes |= flag;
                        AddUnlock(self, index - first);
                        if (bike != 16 && bike != 17) {
                            self->activeSlot->bikeCount++;
                        } else if (self->activeSlot->character == 0) {
                            GameData_CalcBikeParam(self, self->activeSlot->bikeParam, 0, self->activeSlot->partSets,
                                                   self->activeSlot->ownedBikes);
                        }
                    }
                }
                break;
            case 2:
                TEST_CONDITION();
                if (isMet) {
                    u32 flag = 1 << entry->value;

                    if (!(self->activeSlot->ownedDecks & flag)) {
                        self->activeSlot->ownedDecks |= flag;
                        self->activeSlot->newDecks |= flag;
                        AddUnlock(self, index - first);
                    }
                }
                break;
            case 3:
                TEST_CONDITION();
                if (isMet) {
                    u32 flag = 1 << entry->value;

                    if (!(self->activeSlot->openCourses & flag)) {
                        self->activeSlot->openCourses |= flag;
                        self->activeSlot->newCourses |= flag;
                        AddUnlock(self, index - first);
                    }
                }
                break;
            case 4:
                TEST_CONDITION();
                if (isMet) {
                    u32 flag = 1 << entry->value;

                    if (!(self->activeSlot->openCharacters & flag)) {
                        self->activeSlot->openCharacters |= flag;
                        self->activeSlot->newCharacters |= flag;
                        AddUnlock(self, index - first);
                    }
                }
                break;
            case 5:
                if (self->activeSlot->clearCount == 1) {
                    self->wonDp = 5000;
                } else {
                    s32 chance;

                    self->wonDp = 0;
                    chance = rand() % 100;
                    if (chance == 0) {
                        if (rand() % 2 == 0) {
                            self->wonDp = 1000;
                        } else {
                            self->wonDp = 800;
                        }
                    } else if (chance < 5 && chance > 0) {
                        chance = rand() % 4;
                        if (chance == 0) {
                            self->wonDp = 200;
                        } else if (chance == 1) {
                            self->wonDp = 150;
                        } else if (chance == 2) {
                            self->wonDp = 100;
                        } else {
                            self->wonDp = 50;
                        }
                    } else {
                        chance = rand() % 4;
                        if (chance == 0) {
                            self->wonDp = 15;
                        } else if (chance == 1) {
                            self->wonDp = 10;
                        } else if (chance == 2) {
                            self->wonDp = 5;
                        } else if (chance == 3) {
                            self->wonDp = 3;
                        }
                    }
                }
                AddUnlock(self, index - first);
                self->activeSlot->dp += self->wonDp;
                break;
            case 6:
                TEST_CONDITION();
                if (self->activeSlot->clearCount >= 2) {
                    isMet = 0;
                } else if (condition == 0x1000) {
                    if (self->activeSlot->progressFlags & 0x20000) {
                        isMet = 0;
                    }
                } else if (condition == 0x2000) {
                    if (self->activeSlot->progressFlags & 0x40000) {
                        isMet = 0;
                    }
                } else if (condition == 0x4000) {
                    if (self->activeSlot->progressFlags & 0x80000) {
                        isMet = 0;
                    }
                } else if (condition == 0x8000) {
                    if (self->activeSlot->progressFlags & 0x100000) {
                        isMet = 0;
                    }
                }
                if (isMet) {
                    if (entry->value == 0) {
                        s32 counts[5] = {7, 7, 8, 8, 0};
                        s32 level = 0;
                        s32 count;
                        s32 added;
                        s32 k;

                        if (condition == CONDITION_GAME_CLEAR) {
                            count = 45 - self->activeSlot->unk9B0;
                        } else {
                            if (self->activeSlot->progressFlags & 0x20000) {
                                level++;
                            }
                            if (self->activeSlot->progressFlags & 0x40000) {
                                level++;
                            }
                            if (self->activeSlot->progressFlags & 0x80000) {
                                level++;
                            }
                            if (self->activeSlot->progressFlags & 0x100000) {
                                level++;
                            }
                            count = counts[level];
                        }
                        added = 0;
                        if (count > 0) {
                            for (k = self->activeSlot->unk9B0; k < self->activeSlot->unk9B0 + count; k++) {
                                s32 word = k / 32;
                                u32 flag = 1 << (k - word * 32);

                                if (!(self->activeSlot->galleryFlags[word] & flag)) {
                                    self->activeSlot->galleryFlags[word] |= flag;
                                    added++;
                                }
                            }
                            if (added) {
                                AddUnlock(self, index - first);
                            }
                            self->activeSlot->unk9B0 += added;
                        }
                    } else {
                        s32 counts[5] = {7, 7, 8, 8, 0};
                        s32 level = 0;
                        s32 count;
                        s32 added;
                        s32 k;

                        if (condition == CONDITION_GAME_CLEAR) {
                            count = 45 - self->activeSlot->unk9B2;
                        } else {
                            if (self->activeSlot->progressFlags & 0x20000) {
                                level++;
                            }
                            if (self->activeSlot->progressFlags & 0x40000) {
                                level++;
                            }
                            if (self->activeSlot->progressFlags & 0x80000) {
                                level++;
                            }
                            if (self->activeSlot->progressFlags & 0x100000) {
                                level++;
                            }
                            count = counts[level];
                        }
                        added = 0;
                        if (count > 0) {
                            for (k = self->activeSlot->unk9B2; k < self->activeSlot->unk9B2 + count; k++) {
                                s32 word = k / 32 + 2;
                                u32 flag = 1 << (k - word * 32);

                                if (!(self->activeSlot->galleryFlags[word] & flag)) {
                                    self->activeSlot->galleryFlags[word] |= flag;
                                    added++;
                                }
                            }
                            if (added) {
                                AddUnlock(self, index - first);
                            }
                            self->activeSlot->unk9B2 += added;
                            if (condition == 0x1000) {
                                if (!(self->activeSlot->progressFlags & 0x20000)) {
                                    self->activeSlot->progressFlags |= 0x20000;
                                }
                            } else if (condition == 0x2000) {
                                if (!(self->activeSlot->progressFlags & 0x40000)) {
                                    self->activeSlot->progressFlags |= 0x40000;
                                }
                            } else if (condition == 0x4000) {
                                if (!(self->activeSlot->progressFlags & 0x80000)) {
                                    self->activeSlot->progressFlags |= 0x80000;
                                }
                            } else if (condition == 0x8000) {
                                if (!(self->activeSlot->progressFlags & 0x100000)) {
                                    self->activeSlot->progressFlags |= 0x100000;
                                }
                            }
                        }
                    }
                }
                break;
            case 7:
                TEST_CONDITION();
                if (isMet) {
                    if (!(self->activeSlot->progressFlags & 0x1000000)) {
                        self->activeSlot->progressFlags |= 0x1000000;
                        self->activeSlot->newBgms |= 1;
                        AddUnlock(self, index - first);
                    }
                }
                break;
            case 10:
                TEST_CONDITION();
                if (isMet) {
                    if (!(self->activeSlot->progressFlags & 0x4000000)) {
                        self->activeSlot->progressFlags |= 0x4000000;
                        self->activeSlot->newBgms |= 2;
                        AddUnlock(self, index - first);
                    }
                }
                break;
            case 11:
                TEST_CONDITION();
                if (isMet) {
                    if (!(self->activeSlot->progressFlags & 0x8000000)) {
                        self->activeSlot->progressFlags |= 0x8000000;
                        self->activeSlot->newBgms |= 4;
                        AddUnlock(self, index - first);
                    }
                }
                break;
            case 12:
                TEST_CONDITION();
                if (isMet) {
                    s32 isAdded = 0;

                    if (!(self->activeSlot->progressFlags & 0x1000000)) {
                        self->activeSlot->progressFlags |= 0x1000000;
                        self->activeSlot->newBgms |= 1;
                        AddUnlock(self, index - first);
                        isAdded = 1;
                    }
                    if (!(self->activeSlot->progressFlags & 0x4000000)) {
                        self->activeSlot->progressFlags |= 0x4000000;
                        self->activeSlot->newBgms |= 2;
                        if (!isAdded) {
                            AddUnlock(self, index - first);
                        }
                    }
                    if (!(self->activeSlot->progressFlags & 0x8000000)) {
                        self->activeSlot->progressFlags |= 0x8000000;
                        self->activeSlot->newBgms |= 4;
                        if (!isAdded) {
                            AddUnlock(self, index - first);
                        }
                    }
                }
                break;
            case 8:
                TEST_CONDITION();
                if (isMet) {
                    if (!(self->activeSlot->progressFlags & 0x2000000)) {
                        self->activeSlot->progressFlags |= 0x2000000;
                        self->activeSlot->newBgms |= 8;
                        AddUnlock(self, index - first);
                    }
                }
                break;
            case 9:
                if (entry->value == 0) {
                    if (!(self->activeSlot->progressFlags & 0x1000)) {
                        self->activeSlot->progressFlags |= 0x1000;
                        self->activeSlot->newModes |= 2;
                        AddUnlock(self, index - first);
                    }
                } else if (entry->value == 1) {
                    if (!(self->activeSlot->progressFlags & 0x2000)) {
                        self->activeSlot->progressFlags |= 0x2000;
                        self->activeSlot->newModes |= 4;
                        AddUnlock(self, index - first);
                    }
                } else if (entry->value == 2) {
                    if (!(self->activeSlot->progressFlags & 0x4000)) {
                        self->activeSlot->progressFlags |= 0x4000;
                        self->activeSlot->newModes |= 8;
                        AddUnlock(self, index - first);
                    }
                } else if (entry->value == 3) {
                    if (!(self->activeSlot->progressFlags & 0x8000)) {
                        self->activeSlot->progressFlags |= 0x8000;
                    }
                }
                break;
            }
        }
    }
    if (byStage == 0 && condition == CONDITION_GAME_CLEAR) {
        self->activeSlot->clearCount++;
        if (self->activeSlot->clearCount > 999) {
            self->activeSlot->clearCount = 999;
        }
    }
    self->activeSlot->progressFlags |= condition;
    return self->unlockCount;
}
}
#pragma cplusplus reset
