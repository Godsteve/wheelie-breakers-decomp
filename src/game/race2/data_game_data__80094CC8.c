/* game/race2/data_game_data__80094CC8.c: GameData_CalcBikeParam. Belongs to game/race2/data_game_data.c, kept apart because its declarations differ from its neighbours'. */
/* 80094CC8 size 0x3D8 proven: sums parts table values into 5 params */
#include "wb/race2.h"

/* one card, the fields used here */
typedef struct PartCard {
    s16 id; /* 0x0 */
    u16 kind; /* 0x2 0 speed, 1 acceleration, 2 handling */
    u16 unk4; /* 0x4 */
    u16 rarity; /* 0x6 */
} PartCard;
#pragma cplusplus on
extern "C" {
extern CardInfo *gCardInfo;
extern const s16 sBikeSettings[18][8][5]; /* values of each bike, for the bike itself and its part sets 1 to 7 */
extern const s16 sBikeSetParts[18][8][5]; /* parts that make up those sets, in ascending order, -1 none */
PartCard *CardInfo_GetCard(CardInfo *self, s32 card);

#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
static inline void SetBikeSetting(s16 *param, const s16 *setting) {
    param[0] = setting[0];
    param[1] = setting[1];
    param[2] = setting[2];
    param[3] = setting[3];
    param[4] = setting[4];
}

/* Calculates speed, acceleration, handling, LP bonus and slots of a bike with its parts. */
void GameData_CalcBikeParam(GameData *self, s16 *param, s16 bike, s16 *partSet, u32 ownedBikes) {
    s32 i;
    s32 set;
    s32 isChanged;
    s16 parts[5];

    if (bike == 0) {
        if (ownedBikes & 0x10000) {
            bike = 16;
        }
        if (ownedBikes & 0x20000) {
            bike = 17;
        }
    }
    for (i = 0; i < 5; i++) {
        parts[i] = partSet[i];
    }
    set = -1;
    isChanged = 1;
    while (isChanged) {
        isChanged = 0;
        for (i = 0; i < 4; i++) {
            if (parts[i] >= 0 && parts[i + 1] >= 0) {
                if (parts[i] > parts[i + 1]) {
                    s16 part = parts[i];
                    parts[i] = parts[i + 1];
                    parts[i + 1] = part;
                    isChanged = 1;
                }
            } else if (parts[i] < 0 && parts[i + 1] >= 0) {
                s16 part = parts[i];
                parts[i] = parts[i + 1];
                parts[i + 1] = part;
                isChanged = 1;
            }
        }
    }
    for (s32 i = 1; i < 8; i++) {
        s32 isSame = 1;
        for (s32 j = 0; j < 5; j++) {
            if (sBikeSetParts[bike][i][j] >= 0) {
                if (parts[j] != sBikeSetParts[bike][i][j]) {
                    isSame = 0;
                    break;
                }
            } else {
                if (j == 0) {
                    isSame = 0;
                }
                break;
            }
        }
        if (isSame) {
            set = i;
            break;
        }
    }
    if (set >= 0) {
        SetBikeSetting(param, sBikeSettings[bike][set]);
        for (i = 0; i < param[4]; i++) {
            if (partSet[i] >= 0) {
                switch (CardInfo_GetCard(gCardInfo, partSet[i])->rarity) {
                case 0:
                    break;
                case 1:
                    param[3] += 100;
                    break;
                case 2:
                    param[3] += 300;
                    break;
                case 3:
                    param[3] += 500;
                    break;
                }
            }
        }
    } else {
        SetBikeSetting(param, sBikeSettings[bike][0]);
        for (i = 0; i < param[4]; i++) {
            if (partSet[i] >= 0) {
                PartCard *card = CardInfo_GetCard(gCardInfo, partSet[i]);
                if (card != NULL) {
                    switch (card->kind) {
                    case 0:
                        param[0]++;
                        break;
                    case 1:
                        param[1]++;
                        break;
                    case 2:
                        param[2]++;
                        break;
                    }
                    switch (card->rarity) {
                    case 0:
                        break;
                    case 1:
                        param[3] += 100;
                        break;
                    case 2:
                        param[3] += 300;
                        break;
                    case 3:
                        param[3] += 500;
                        break;
                    }
                }
            }
        }
    }
}
}
#pragma cplusplus reset
