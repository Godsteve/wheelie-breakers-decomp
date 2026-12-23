/* game/race2/data_game_data__800940E8.c: GameData_SetPlayerCharacter. Belongs to game/race2/data_game_data.c, kept apart because its declarations differ from its neighbours'. */
/* 800940E8 size 0x1A0 proven: writes racer char/gear/params from profile */
#include "wb/race2.h"

#include "wb/lib_r4c.h"
extern TextData *gTextData;
const char *TextData_GetText(TextData *self, s32 group, s32 sub, s32 id);
void GameData_CalcBikeParam(void *self, s16 *param, s16 bike, s16 *partSet, u32 ownedBikes);
/* the part of SaveSlot from its name on */
typedef struct Profile {
    char name[0x20]; /* 0x0 */
    char bikeName[0x20]; /* 0x20 */
    u8 unk40[0x8];
    u32 ownedBikes; /* 0x48 */
    u8 unk4C[0xC];
    s16 partSets[16][5]; /* 0x58 */
    u8 unkF8[0x2A8];
    s16 helmet; /* 0x3A0 */
    s16 suit; /* 0x3A2 */
    u8 unk3A4[0x4C8];
} Profile; /* size 0x86C */
/* GameData with the profiles as structs */
typedef struct GameDataRace {
    u8 unk0[0x3218];
    s16 racerChar[8]; /* 0x3218 */
    s16 racerBike[8]; /* 0x3228 */
    s16 racerHelmet[8]; /* 0x3238 */
    s16 racerSuit[8]; /* 0x3248 */
    u8 unk3258[0x1D0];
    s16 racerBikeParam[8][5]; /* 0x3428 */
    u8 unk3478[0x40];
    s32 playerPad[8]; /* 0x34B8 */
    const char *racerName[8]; /* 0x34D8 */
    const char *bikeName[8]; /* 0x34F8 */
    u8 unk3518[0xBC];
    Profile profile[4]; /* 0x35D4 */
    u8 unk5784[0x1EC];
    s32 playerAltColour[4]; /* 0x5970 bit of the character when the other colour was picked, or 0 */
} GameDataRace;

/* Fills the racer entry of a player: name, clothes and bike values come from the profile of the pad used.
 * The bike name comes from the profile only for character 0, otherwise from the texts. */
void GameData_SetPlayerCharacter(GameDataRace *self, s32 player, s16 character, s32 isAltColour) {
    s32 pad;

    self->racerChar[player] = character;
    self->racerBike[player] = 0;
    pad = self->playerPad[player];
    if (character == 0) {
        self->bikeName[player] = self->profile[pad].bikeName;
    } else {
        TextData *textData = gTextData;
        u32 textId = sCharacterNameTexts[character];

        self->racerName[player] = TextData_GetText(textData, TEXT_GROUP(textId), TEXT_SUB(textId), TEXT_NUMBER(textId));
        textId = sBikeNameTexts[character];
        self->bikeName[player] = TextData_GetText(textData, TEXT_GROUP(textId), TEXT_SUB(textId), TEXT_NUMBER(textId));
    }
    self->racerName[player] = self->profile[pad].name;
    self->racerSuit[player] = self->profile[pad].suit;
    self->racerHelmet[player] = self->profile[pad].helmet;
    GameData_CalcBikeParam(self, self->racerBikeParam[player], character, self->profile[pad].partSets[character],
                           self->profile[pad].ownedBikes);
    if (isAltColour) {
        self->playerAltColour[player] = sCharacterBits[character];
    } else {
        self->playerAltColour[player] = 0;
    }
}
