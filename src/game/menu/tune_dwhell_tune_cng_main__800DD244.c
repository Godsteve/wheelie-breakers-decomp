/* game/menu/tune_dwhell_tune_cng_main__800DD244.c: CDwhellTuneCngMain_Exec. Belongs to game/menu/tune_dwhell_tune_cng_main.c, kept apart because its declarations differ from its neighbours'. */
/* 800DD244 size 0x230 proven: vtable slot +0c of RTTI class CDwhellTuneCngMain */
#include "wb/menu.h"

#pragma use_lmw_stmw off
typedef struct Anm {
    /* 0x00 */ u8 unk0[0x20];
    /* 0x20 */ s32 length;
} Anm;

void Anm_Restart(Anm *self);
void *Anm_GetObj(Anm *self);
void Anm_SetFrame(Anm *self, f32 frame);
void Anm_dtor(Anm *self, s32 flag);
void Model_SetAnim(void *model, void *anmObj);
void Model_dtor(void *self, s32 flag);
typedef struct CngViewPart {
    /* 0x0 */ void *model;
    /* 0x4 */ Vec3f *pos;
    /* 0x8 */ Anm **anims;
    /* 0xC */ s32 animCount;
} CngViewPart; /* size 0x10 */

typedef struct DwhellTuneCngView {
    /* 0x00 */ void *menuData;
    /* 0x04 */ void *unk4;
    /* 0x08 */ void *frameModel;
    /* 0x0C */ Vec3f *framePos;
    /* 0x10 */ CngViewPart parts[4]; /* arrows, then one gauge per parameter */
    /* 0x50 */ CTextPaneSet *panes;
    /* 0x54 */ const char *paramNames[3];
    /* 0x60 */ u8 unk60[8];
    /* 0x68 */ const char *bikeNames[18];
    /* 0xB0 */ const char *bikeName;
    /* 0xB4 */ u8 unkB4[0xC];
    /* 0xC0 */ Vec3f scale;
    /* 0xCC */ void *preview;
    /* 0xD0 */ void *res;
    /* 0xD4 */ CButtonGuide *buttonGuide;
} DwhellTuneCngView; /* size 0xD8 */

typedef struct BikeParam {
    /* 0x0 */ s16 speed;
    /* 0x2 */ s16 unk2;
    /* 0x4 */ s16 unk4;
    /* 0x6 */ s16 unk6;
    /* 0x8 */ s16 cardCount;
    /* 0xA */ s16 unkA;
} BikeParam;
typedef struct BikeSave {
    /* 0x000 */ u8 unk0[0x20];
    /* 0x020 */ char bikeName[0x20];
    /* 0x040 */ u32 bikeId;
    /* 0x044 */ u8 unk44[4];
    /* 0x048 */ u32 ownedBikes; /* one bit per bike id */
    /* 0x04C */ s16 cardCount;
    /* 0x04E */ u8 unk4E[0xA];
    /* 0x058 */ s16 partSets[16][5];
    /* 0x0F8 */ u8 unkF8[0x2A8];
    /* 0x3A0 */ s16 characterId;
    /* 0x3A2 */ s16 unk3A2;
} BikeSave;

typedef struct SaveSlot {
    /* 0x0 */ s32 used;
    /* 0x4 */ BikeSave data;
} SaveSlot;

typedef struct DwhellTuneCngMain {
    /* 0x00 */ void **vtable;
    /* 0x04 */ u8 state;
    /* 0x08 */ s32 unk8;
    /* 0x0C */ DwhellTuneCngView *view;
    /* 0x10 */ s8 cursor;
    /* 0x14 */ s32 bikeCount;
    /* 0x18 */ s16 cardCount;
    /* 0x1C */ s32 unk1C;
    /* 0x20 */ s16 bikeIds[16];
} DwhellTuneCngMain; /* size 0x40 */

extern void *gGameData;
SaveSlot *GameData_GetActiveSlot(void *self);
void GameData_CalcBikeParam(void *self, BikeParam *param, s16 bikeId, s16 *partSets, u32 ownedBikes);
void CDwhellTuneCngView_SetBike(DwhellTuneCngView *self, s16 bikeId, s16 characterId, s16 riderColour, BikeParam *param, const char *defaultName);
extern void *gSoundManager;
extern const f32 lbl_803B2FA8; /* 1.0f, default volume */
void SoundManager_Play(void *self, u32 soundId, void *handle, s32 loop, s32 fadeFrames, f32 volume, f32 pitch);
extern void *g_padManager;
s32 Pad_IsRepeatRaw(void *self, s32 pad, u32 buttons);
void CDwhellTuneCngView_PlayArrow(DwhellTuneCngView *self, u32 direction);

/* Runs one frame of the "change Duel Runner" screen. Left and right (1, 2) go through the owned runners, A
 * (0x800) takes the shown one, B (0x400) leaves without storing here; CDwhellTuneMenu_SetProc then still stores
 * the runner at the cursor. Only the first controller is read. Returns 0 when the screen is left. */
s32 CDwhellTuneCngMain_Exec(DwhellTuneCngMain *self) {
    void *pads;
    s32 direction;
    BikeParam param;
    s8 oldCursor;
    s16 bikeId;

    pads = g_padManager;
    switch (self->state) {
    case 2: {
        BikeSave *const save = &GameData_GetActiveSlot(gGameData)->data;

        oldCursor = self->cursor;
        direction = 0;
        if (Pad_IsRepeatRaw(pads, 0, 1)) {
            self->cursor--;
        } else if (Pad_IsRepeatRaw(pads, 0, 2)) {
            self->cursor++;
            direction = 1;
        } else if (Pad_IsRepeatRaw(pads, 0, 0x800)) {
            SoundManager_Play(gSoundManager, 0x4FC, 0, 0, 0, lbl_803B2FA8, 1.0f);
            /* A: store the runner and its number of card places */
            save->bikeId = self->bikeIds[self->cursor];
            save->cardCount = self->cardCount;
            return 0;
        } else if (Pad_IsRepeatRaw(pads, 0, 0x400)) {
            SoundManager_Play(gSoundManager, 0x4F9, 0, 0, 0, lbl_803B2FA8, 1.0f);
            return 0;
        }
        /* the runners form a ring */
        if (self->cursor >= self->bikeCount) {
            self->cursor = 0;
        } else if (self->cursor < 0) {
            self->cursor = self->bikeCount - 1;
        }
        /* show the new runner with its values */
        if (oldCursor != self->cursor) {

            SoundManager_Play(gSoundManager, 0x4FB, 0, 0, 0, lbl_803B2FA8, 1.0f);
            CDwhellTuneCngView_PlayArrow(self->view, direction);
            bikeId = self->bikeIds[self->cursor];
            GameData_CalcBikeParam(gGameData, &param, bikeId, save->partSets[bikeId], save->ownedBikes);
            CDwhellTuneCngView_SetBike(self->view, bikeId, save->characterId, save->unk3A2, &param, save->bikeName);
            self->cardCount = param.cardCount;
        }
        break;
    }
    case 3:
        return 0;
    }
    return 1;
}
