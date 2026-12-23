/* game/menu/matchup_match_up_opponent__800F5DE0.c: CMatchUpOpponentSelect_Exec. Belongs to game/menu/matchup_match_up_opponent.c, kept apart because its declarations differ from its neighbours'. */
/* 800F5DE0 size 0xDF0 proven: cursor over 15 characters plus OK cell, preview of rider and bike */
#include "wb/menu.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#pragma readonly_strings on
extern "C" {
typedef struct Anm {
    /* 0x00 */ u8 unk0[0x20];
    /* 0x20 */ s32 length;
} Anm;

/* the choice of the opponents of a match-up race: fifteen characters and the start button */
typedef struct OpponentSelect {
    /* 0x000 */ u8 unk0[8];
    /* 0x008 */ CTextPaneSet *paneSets;
    /* 0x00C */ const char *texts[21];  /* [0] title, [1..15] names, [16] locked, [17] help of the start button, [18] help */
    /* 0x060 */ u8 unk60[0xC];
    /* 0x06C */ s32 cursor;
    /* 0x070 */ u8 unk70[0x18];
    /* 0x088 */ u8 unk88[8];
    /* 0x090 */ void *models[17];
    /* 0x0D4 */ void *posModels[17];
    /* 0x118 */ void *lockedModels[15];
    /* 0x154 */ Anm *lockedAnms[15];
    /* 0x190 */ Anm *anms[62];          /* four for each button */
    /* 0x288 */ Vec3f modelPos[17];
    /* 0x354 */ u8 isAccepted;
    /* 0x355 */ u8 unk355[0x10B];
    /* 0x460 */ s32 isSelected[15];
    /* 0x49C */ s32 opponentCount;
    /* 0x4A0 */ s32 selectedCount;
    /* 0x4A4 */ s32 unk4A4;
    /* 0x4A8 */ void *voice;
    /* 0x4AC */ s32 isOpen[15];
    /* 0x4E8 */ void *ridePreview;
    /* 0x4EC */ CButtonGuide *buttonGuide;
    /* 0x4F0 */ u8 widescreen;
    /* 0x4F4 */ f32 widthScale;
    /* 0x4F8 */ u8 isPreviewVisible;
    /* 0x4F9 */ u8 previewWait;      /* frames until the picture is loaded and shown */
    /* 0x4FA */ s16 character;
    /* 0x4FC */ s32 playerCount;
    /* 0x500 */ Vec3f newMarkOffset;
    /* 0x50C */ CNewMark *newMarks[15];
    /* 0x548 */ u8 isNew[15];
    /* 0x557 */ u8 canStart;            /* the last button can be used once an opponent is chosen */
} OpponentSelect;

typedef struct SaveSlot {
    u8 unk0[0x8A0];
    u32 openCharacters;         /* 0x8A0 one bit for each character */
    u8 unk8A4[0x120];
    u32 newCharacters;          /* 0x9C4 one bit for each character */
} SaveSlot;

typedef struct GameData {
    u8 unk0[0x7B35];
    u8 isChanged;               /* 0x7B35 */
} GameData;

extern GameData *gGameData;
extern void *gMenuData;
extern void *g_padManager;
extern void *gSoundManager;
extern const f32 lbl_803B2FA8;        /* volume of the system sounds */

s32 rand(void);
s32 Pad_IsRepeatAny(void *self, u32 buttons);
s32 Pad_IsTrigAny(void *self, u32 buttons);
void SoundManager_Play(void *self, u32 soundId, void **handle, s32 speaker, s32 fadeFrames, f32 volume, f32 pitch);
void SoundManager_Stop(void *self, void **handle, s32 fadeFrames);
void GameData_ClearCpuRacers(GameData *self);
void GameData_AddCpuRacer(GameData *self, s32 character);
SaveSlot *GameData_GetActiveSlot(GameData *self);
void MenuData_SetHelpText(void *self, const char *text);
void Anm_Restart(Anm *self);
void *Anm_GetObj(Anm *self);
void Model_SetAnim(void *self, void *obj);
void CRidePreview_Update(void *self);
void CRidePreview_SetBike(void *self, s32 view, s16 bike, s16 colour);
void CRidePreview_SetRider(void *self, s16 character, s16 costume);

/* the characters behind the buttons; the first constant of this file */
static const s16 sCharacters[15] = {1, 2, 4, 5, 6, 3, 7, 8, 10, 9, 11, 12, 15, 13, 14};

/* sounds of the voice of each character: three to choose from */
static const s32 sVoices[15][3] = {
    {845, 846, 847},
    {381, 382, 383},
    {243, 244, 245},
    {480, 481, 482},
    {531, 532, 533},
    {751, 752, 753},
    {292, 293, 294},
    {574, 575, 576},
    {336, 337, 338},
    {709, 710, 711},
    {433, 434, 435},
    {802, 803, 804},
    {901, 902, 903},
    {617, 618, 619},
    {663, 664, 665},
};

static inline void PlaySystemSound(u32 soundId) {
    SoundManager_Play(gSoundManager, soundId, NULL, 0, 0, lbl_803B2FA8, 1.0f);
}

static inline void Button_Play(OpponentSelect *self, s32 button, s32 anm) {
    s32 no = button * 4 + anm;

    Anm_Restart(self->anms[no]);
    Model_SetAnim(self->models[button], Anm_GetObj(self->anms[no]));
}

static inline void GameData_ClearNewCharacter(GameData *self, s32 character) {
    u32 mask = 1 << character;

    mask = ~mask;
    GameData_GetActiveSlot(self)->newCharacters &= mask;
    gGameData->isChanged = 1;
}

/* The characters are two columns of eight and seven: up and down move inside a column, left and right change it.
   Button 15, reached with right from the second column, is the start.
   Returns 0 when the menu ends. */
s32 CMatchUpOpponentSelect_Exec(OpponentSelect *self) {
    if (!self->isPreviewVisible) {
        self->previewWait++;
        if (self->previewWait == 10) {
            CRidePreview_SetBike(self->ridePreview, 0, self->character, 0);
            CRidePreview_SetRider(self->ridePreview, self->character, 0);
        } else if (self->previewWait > 40) {
            self->isPreviewVisible = 1;
        }
    }
    CRidePreview_Update(self->ridePreview);

    void *pads = g_padManager;
    s32 isUsed = 0;
    for (s32 player = 0; player < self->playerCount; player++) {
        s32 oldCursor = self->cursor;

        if (Pad_IsRepeatAny(pads, 4)) {
            self->cursor++;
            if (oldCursor <= 7) {
                if (self->cursor > 7) {
                    self->cursor = 0;
                }
            } else if (self->cursor > 14) {
                self->cursor = 8;
                MenuData_SetHelpText(gMenuData, self->texts[18]);
            }
            if (!self->isOpen[self->cursor]) {
                for (s32 i = self->cursor; i < 16; i++) {
                    if (self->cursor <= 7) {
                        if (i > 7) {
                            i = 0;
                        }
                    } else if (i > 14) {
                        i = 8;
                    }
                    if (self->isOpen[i]) {
                        self->cursor = i;
                        break;
                    }
                }
            }
            PlaySystemSound(1275);
            isUsed = 1;
        } else if (Pad_IsRepeatAny(pads, 8)) {
            self->cursor--;
            if (self->cursor == 14) {
                MenuData_SetHelpText(gMenuData, self->texts[18]);
                if (!self->isOpen[self->cursor]) {
                    for (s32 i = 13; i >= 0; i--) {
                        if (self->isOpen[i]) {
                            self->cursor = i;
                            break;
                        }
                    }
                }
            } else if (oldCursor <= 7) {
                if (self->cursor < 0) {
                    self->cursor = 7;
                }
            } else if (self->cursor < 8) {
                self->cursor = 14;
            }
            if (!self->isOpen[self->cursor]) {
                for (s32 i = self->cursor; i > -2; i--) {
                    if (self->cursor <= 7) {
                        if (i < 0) {
                            i = 7;
                        }
                    } else if (i < 8) {
                        i = 14;
                    }
                    if (self->isOpen[i]) {
                        self->cursor = i;
                        break;
                    }
                }
            }
            PlaySystemSound(1275);
            isUsed = 1;
        } else if (Pad_IsRepeatAny(pads, 1)) {
            if (self->cursor == 15) {
                PlaySystemSound(1275);
                self->cursor--;
                MenuData_SetHelpText(gMenuData, self->texts[18]);
                if (!self->isOpen[self->cursor]) {
                    for (s32 i = 13; i >= 0; i--) {
                        if (self->isOpen[i]) {
                            self->cursor = i;
                            break;
                        }
                    }
                }
            } else if (self->cursor >= 8) {
                self->cursor -= 8;
                PlaySystemSound(1275);
                if (oldCursor == 14) {
                    for (s32 i = self->cursor; i < 16; i--) {
                        if (i < 0) {
                            i = 7;
                        }
                        if (self->isOpen[i]) {
                            self->cursor = i;
                            break;
                        }
                    }
                } else {
                    for (s32 i = self->cursor; i < 16; i++) {
                        i %= 15;
                        if (self->isOpen[i]) {
                            self->cursor = i;
                            break;
                        }
                    }
                }
            }
            isUsed = 1;
        } else if (Pad_IsRepeatAny(pads, 2)) {
            if (self->cursor < 7) {
                PlaySystemSound(1275);
                self->cursor += 8;
                if (oldCursor == 0 || oldCursor == 1) {
                    for (s32 i = self->cursor; i < 16; i++) {
                        i %= 15;
                        if (self->isOpen[i]) {
                            self->cursor = i;
                            break;
                        }
                    }
                } else {
                    for (s32 i = self->cursor; i < 16; i--) {
                        if (i < 8) {
                            i = 14;
                        }
                        if (self->isOpen[i]) {
                            self->cursor = i;
                            break;
                        }
                    }
                }
            } else if (self->cursor == 7) {
                PlaySystemSound(1275);
                self->cursor = 14;
                for (s32 i = self->cursor; i < 16; i--) {
                    if (i < 8) {
                        i = 14;
                    }
                    if (self->isOpen[i]) {
                        self->cursor = i;
                        break;
                    }
                }
            } else if (self->canStart) {
                if (self->selectedCount != 0 && self->cursor != 15) {
                    self->cursor = 15;
                    MenuData_SetHelpText(gMenuData, self->texts[17]);
                    PlaySystemSound(1275);
                }
            } else if (self->cursor != 15) {
                PlaySystemSound(1275);
                self->cursor = 15;
                MenuData_SetHelpText(gMenuData, self->texts[17]);
            }
            isUsed = 1;
        } else if (Pad_IsTrigAny(pads, 0x800)) {
            if (self->cursor == 15) {
                PlaySystemSound(1276);
                GameData *data = gGameData;
                GameData_ClearCpuRacers(data);
                for (s32 i = 0; i < 15; i++) {
                    if (self->isSelected[i] == 1) {
                        GameData_AddCpuRacer(data, sCharacters[i]);
                    }
                }
                self->isAccepted = 1;
                return 0;
            }
            /* the original tests the free places twice */
            if ((self->selectedCount >= self->opponentCount && self->isSelected[self->cursor] == 1)
                || self->selectedCount < self->opponentCount || self->selectedCount < self->opponentCount) {
                self->isSelected[self->cursor] = (self->isSelected[self->cursor] + 1) % 2;
                if (self->isSelected[self->cursor] == 1) {
                    Button_Play(self, (u8)self->cursor, 2);
                    if (self->voice != NULL) {
                        SoundManager_Stop(gSoundManager, &self->voice, 0);
                    }
                    rand();
                    PlaySystemSound(1276);
                } else {
                    PlaySystemSound(1270);
                    Button_Play(self, (u8)self->cursor, 1);
                }
                self->selectedCount = 0;
                for (s32 i = 0; i < 15; i++) {
                    if (self->isSelected[i] == 1) {
                        self->selectedCount++;
                    }
                }
                s32 current = self->cursor;
                self->cursor++;
                if (self->selectedCount == self->opponentCount) {
                    self->cursor = 15;
                } else {
                    s32 next = self->cursor;

                    for (s32 i = 0; i < 16; i++) {
                        if (next == 15 && self->selectedCount > 0) {
                            break;
                        }
                        if (self->selectedCount <= 0 && next >= 15) {
                            next = current;
                        }
                        if (self->isOpen[next]) {
                            break;
                        }
                        next++;
                    }
                    self->cursor = next;
                    Button_Play(self, (u8)self->cursor, 0);
                }
            } else {
                PlaySystemSound(1277);
            }
            isUsed = 1;
        } else if (Pad_IsTrigAny(pads, 0x400)) {
            self->isAccepted = 0;
            PlaySystemSound(1273);
            return 0;
        }

        if (oldCursor != self->cursor) {
            if (self->cursor < 0) {
                self->cursor += 16;
            } else if (self->cursor >= 15) {
                self->cursor %= 16;
                if (!self->isOpen[self->cursor]) {
                    for (s32 i = self->cursor; i < 16; i++) {
                        if (self->isOpen[i]) {
                            self->cursor = i;
                            break;
                        }
                    }
                }
            }
            if (oldCursor != 15) {
                if (self->isSelected[oldCursor] != 1) {
                    Button_Play(self, (u8)oldCursor, 1);
                } else {
                    Button_Play(self, (u8)oldCursor, 2);
                }
            } else {
                Button_Play(self, (u8)oldCursor, 1);
            }
            Button_Play(self, (u8)self->cursor, 0);
            /* the picture is shown again when the cursor rests */
            if (self->cursor != 15) {
                self->character = sCharacters[self->cursor];
                self->previewWait = 0;
                self->isPreviewVisible = 0;
                CRidePreview_SetBike(self->ridePreview, 0, -1, 0);
                CRidePreview_SetRider(self->ridePreview, -1, 0);
            } else {
                self->character = -1;
                self->previewWait = 0;
                self->isPreviewVisible = 0;
                CRidePreview_SetBike(self->ridePreview, 0, -1, 0);
                CRidePreview_SetRider(self->ridePreview, -1, 0);
            }
            if (self->cursor != 15 && self->isNew[self->cursor]) {
                GameData_ClearNewCharacter(gGameData, sCharacters[self->cursor]);
            }
        }
        if (isUsed) {
            break;
        }
    }
    return 1;
}
}
#pragma cplusplus reset
