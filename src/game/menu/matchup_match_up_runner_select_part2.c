/* game/menu/matchup_match_up_runner_select_part2.c  0x80108F90-0x801093B8. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"


/* 80108F90 size 0x428 proven: each player's list up/down, decide, cancel */
#pragma use_lmw_stmw off
#pragma cplusplus on
extern "C" {
typedef struct RunnerSelect {
    u8 unk0[0x168];
    s16 bikes[4][16];      /* 0x168 bikes each player can take */
    s32 bikeCount[4];      /* 0x1E8 */
    u8 unk1F8[0xC];
    s32 cursor[6];              /* 0x204 */
    void *models[18];           /* 0x21C the first ones are the names of the players */
    void *models2[18];          /* 0x264 */
    void *cursorAnims[8];       /* 0x2AC next and previous of each player */
    void *arrowAnims[4];        /* 0x2CC */
    u8 unk2DC[0xD8];
    u8 isDecided;               /* 0x3B4 */
    u8 unk3B5[7];
    s32 playerCount;            /* 0x3BC */
    s32 readyCount;             /* 0x3C0 */
    u8 isReady[4];              /* 0x3C4 */
    u8 isAltColour[4];          /* 0x3C8 A was pressed with Z and C held */
    void *preview;              /* 0x3CC */
    s16 suits[4];               /* 0x3D0 */
} RunnerSelect;

extern void *g_padManager;
extern void *gGameData;
extern void *gSoundManager;
extern const f32 lbl_803B2FA8;  /* 1.0f, default volume */
void CRidePreview_Update(void *self);
void CRidePreview_SetBike(void *self, s32 player, s16 character, s16 suit);
s32 GameData_GetPlayerPad(void *self, s32 player);
void GameData_SetPlayerCharacter(void *self, s32 player, s16 character, s32 isAltColour);
s32 Pad_IsTrig(void *self, s32 pad, u32 buttons);
s32 Pad_IsRepeat(void *self, s32 pad, u32 buttons);
s32 Pad_IsHold(void *self, s32 pad, u32 buttons);
void SoundManager_Play(void *self, u32 soundId, void *owner, s32 a, s32 b, f32 volume, f32 pitch);
void Anm_Restart(void *anm);
void *Anm_GetObj(void *anm);
void Model_SetAnim(void *model, void *obj);

/* Runs one frame of the Duel Runner choice for all players. Returns 1 while the screen stays open and 0 when it
 * is finished; isDecided then tells whether everybody has chosen (1) or the players went back (0). */
s32 CMatchUpRunnerSelect_Exec(RunnerSelect *self) {
    void *padManager = g_padManager;

    CRidePreview_Update(self->preview);
    for (s32 i = 0; i < self->playerCount; i++) {
        s32 pad = GameData_GetPlayerPad(gGameData, i);
        s32 oldCursor = self->cursor[i];

        /* B: go back if nobody is ready yet, otherwise take back the own choice */
        if (Pad_IsRepeat(padManager, pad, 0x400)) {
            s32 waiting = 0;

            for (s32 k = 0; k < self->playerCount; k++) {
                if (!self->isReady[k]) {
                    waiting++;
                }
            }
            if (waiting == self->playerCount) {
                self->isDecided = 0;
                SoundManager_Play(gSoundManager, 0x4F9, 0, 0, 0, lbl_803B2FA8, 1.0f);
                return 0;
            }
            if (self->isReady[i]) {
                SoundManager_Play(gSoundManager, 0x4F9, 0, 0, 0, lbl_803B2FA8, 1.0f);
                self->isReady[i] = 0;
                self->readyCount--;
            }
        /* down and up: next or previous runner, locked while ready */
        } else if (Pad_IsRepeat(padManager, pad, 4)) {
            if (!self->isReady[i]) {
                self->cursor[i]++;
                void **anm = &self->cursorAnims[i * 2];
                Anm_Restart(*anm);
                Model_SetAnim(self->models[i], Anm_GetObj(*anm));
                SoundManager_Play(gSoundManager, 0x4FB, 0, 0, 0, lbl_803B2FA8, 1.0f);
            }
        } else if (Pad_IsRepeat(padManager, pad, 8)) {
            if (!self->isReady[i]) {
                self->cursor[i]--;
                void **anm = &self->cursorAnims[i * 2 + 1];
                Anm_Restart(*anm);
                Model_SetAnim(self->models[i], Anm_GetObj(*anm));
                SoundManager_Play(gSoundManager, 0x4FB, 0, 0, 0, lbl_803B2FA8, 1.0f);
            }
        /* left and right are read, but do nothing */
        } else if (Pad_IsRepeat(padManager, pad, 1)) {
        } else if (Pad_IsRepeat(padManager, pad, 2)) {
        /* A: ready, or take it back */
        } else if (Pad_IsTrig(padManager, pad, 0x800)) {
            if (!self->isReady[i]) {
                self->isReady[i] = 1;
                self->readyCount++;
                /* holding buttons 1 (0x200) and 2 (0x100) while pressing A sets isAltColour, which is passed on with the choice */
                if (Pad_IsHold(padManager, pad, 0x200) && Pad_IsHold(padManager, pad, 0x100)) {
                    self->isAltColour[i] = 1;
                } else {
                    self->isAltColour[i] = 0;
                }
                SoundManager_Play(gSoundManager, 0x4FC, 0, 0, 0, lbl_803B2FA8, 1.0f);
            } else {
                SoundManager_Play(gSoundManager, 0x4F9, 0, 0, 0, lbl_803B2FA8, 1.0f);
                self->isReady[i] = 0;
                self->readyCount--;
            }
        }
        /* everybody is ready: store the choices and leave */
        if (self->readyCount == self->playerCount) {
            for (s32 k = 0; k < self->playerCount; k++) {
                GameData_SetPlayerCharacter(gGameData, k, self->bikes[k][self->cursor[k]], self->isAltColour[k]);
            }
            self->isDecided = 1;
            return 0;
        }
        /* cursor has moved: wrap around the list and show the new runner */
        if (oldCursor != self->cursor[i]) {
            if (self->cursor[i] < 0) {
                self->cursor[i] = self->bikeCount[i] - 1;
            } else if (self->cursor[i] > self->bikeCount[i] - 1) {
                self->cursor[i] %= self->bikeCount[i];
            }
            CRidePreview_SetBike(self->preview, i, self->bikes[i][self->cursor[i]], self->suits[i]);
        }
    }
    return 1;
}
}
#pragma cplusplus reset
