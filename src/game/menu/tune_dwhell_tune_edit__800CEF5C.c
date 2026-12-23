/* game/menu/tune_dwhell_tune_edit__800CEF5C.c: CDwhellTuneView_SetBike. Belongs to game/menu/tune_dwhell_tune_edit.c, kept apart because its declarations differ from its neighbours'. */
/* 800CEF5C size 0xB8 tested: stores bike id and colour, resets load timer, name copy | live: off: name changes but the old runner stays */
#include "wb/menu.h"

typedef struct TuneViewModel {
    /* 0x0 */ void *model;
    /* 0x4 */ CTextPaneSet *pane;   /* position in the layout */
    /* 0x8 */ u8 visible;
} TuneViewModel; /* size 0xC */

typedef struct TuneViewPart {
    /* 0x00 */ void *model;
    /* 0x04 */ CTextPaneSet *pane;
    /* 0x08 */ u8 visible;
    /* 0x0C */ void **anims;
    /* 0x10 */ s32 animCount;
} TuneViewPart; /* size 0x14 */

typedef struct TuneView {
    /* 0x000 */ void *res;
    /* 0x004 */ CTextPaneSet *panes;
    /* 0x008 */ TuneViewModel models[4];
    /* 0x038 */ TuneViewModel slotModels[5];
    /* 0x074 */ TuneViewPart gauges[3];
    /* 0x0B0 */ TuneViewPart setEffect;
    /* 0x0C4 */ TuneViewPart unkC4;
    /* 0x0D8 */ TuneViewPart cursor;
    /* 0x0EC */ CCardThumb *thumbs[5];
    /* 0x100 */ CCardThumb *setThumb;       /* card that is being put in */
    /* 0x104 */ s32 cards[5];
    /* 0x118 */ char bikeName[0x80];
    /* 0x198 */ const char *texts[3];
    /* 0x1A4 */ u8 unk1A4[0x10];
    /* 0x1B4 */ void *preview;              /* CRidePreview */
    /* 0x1B8 */ u8 unk1B8[0x48];
    /* 0x200 */ const char *firstName;
    /* 0x204 */ u8 cursorSlot;
    /* 0x205 */ u8 unk205;
    /* 0x206 */ s16 bike;
    /* 0x208 */ s16 colour;
    /* 0x20A */ u8 unk20A;
    /* 0x20B */ u8 unk20B;
    /* 0x20C */ s32 unk20C;
    /* 0x210 */ u8 isNew[1];
} TuneView;
typedef struct SaveSlotBikes {
    u8 unk0[0x9B8];
    u32 newBikes;       /* 0x9B8: one bit per bike */
} SaveSlotBikes;
typedef struct GameDataDirty {
    u8 unk0[0x7B35];
    u8 modified;        /* 0x7B35 */
} GameDataDirty;
extern GameDataDirty *gGameData;
SaveSlotBikes *GameData_GetActiveSlot(GameDataDirty *self);
void CRidePreview_SetBike(void *preview, s32 view, s16 bike, s16 colour);
void *memcpy(void *dst, const void *src, u32 size);

/* Shows another Duel Runner on the tuning screen: passes the colour to the 3D preview, clears its NEW mark in the save
 * slot and copies its name. The parameters character and bikeParam are not used here. */
void CDwhellTuneView_SetBike(TuneView *self, s32 bike, s16 character, s16 colour, const void *bikeParam, const char *name) {
    u32 mask;
    SaveSlotBikes *slot;

    /* bike id -1: no bike is loaded here, the preview only gets the colour and goes to its state 3 */
    CRidePreview_SetBike(self->preview, 0, -1, colour);
    self->bike = bike;
    self->colour = colour;
    self->unk20A = 0;
    self->unk20B = 0;
    /* the runner has now been seen: clear its bit in the "new bikes" mask of the save */
    if (self->isNew[bike]) {
        mask = 1 << bike;
        mask = ~mask;
        slot = GameData_GetActiveSlot(gGameData);
        slot->newBikes &= mask;
        gGameData->modified = 1;
    }
    if (name != NULL) {
        memcpy(self->bikeName, name, sizeof(self->bikeName));
    }
    /* keep the first name that was ever set */
    if (self->firstName == NULL) {
        self->firstName = name;
    }
}
