/* game/menu/tune_dwhell_tune_edit__800CED44.c: CDwhellTuneView_RemoveCard. Belongs to game/menu/tune_dwhell_tune_edit.c, kept apart because its declarations differ from its neighbours'. */
/* 800CED44 size 0x90 proven: deletes thumb, id = -1, sound 4f6 */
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
extern void *gSoundManager;
extern const f32 lbl_803B2FA8; /* 1.0f, default volume */
void SoundManager_Play(void *self, u32 soundId, void *handle, s32 loop, s32 fadeFrames, f32 volume, f32 pitch);

void *CCardThumb_dtor(CCardThumb *self, s32 flag);

/* Takes the card out of a slot of the Duel Runner view and frees its picture. The sound is only played when
 * there was a card. */
void CDwhellTuneView_RemoveCard(TuneView *self, u8 slot) {
    if (self->thumbs[slot] != NULL) {
        CCardThumb_dtor(self->thumbs[slot], 1);
        self->thumbs[slot] = NULL;
    }
    if (self->cards[slot] != -1) {
        SoundManager_Play(gSoundManager, 0x4F6, 0, 0, 0, lbl_803B2FA8, 1.0f);
    }
    self->cards[slot] = -1;
}
