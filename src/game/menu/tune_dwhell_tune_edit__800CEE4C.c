/* game/menu/tune_dwhell_tune_edit__800CEE4C.c: CDwhellTuneView_StartSetEffect. Belongs to game/menu/tune_dwhell_tune_edit.c, kept apart because its declarations differ from its neighbours'. */
/* 800CEE4C size 0xFC tested: big thumb plus 3 anims reset, flag b8 | live: off: card is set without the scan effect */
#include "wb/menu.h"

#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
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
void *operator_new(u32 size, s32 heap);
void *CCardThumb_dtor(CCardThumb *self, s32 flag);
CCardThumb *CCardThumb_ctor(CCardThumb *self);
void CCardThumb_SetCard(CCardThumb *self, u8 card);
void CCardThumb_SetSize(CCardThumb *self, u32 size);
void CCardThumb_SetPos(CCardThumb *self, const Vec3f *pos);
void *memcpy(void *dst, const void *src, u32 size);
void *memset(void *dst, s32 value, u32 size);
void Anm_Restart(void *anm);

static inline CCardThumb *CCardThumb_New(void) {
    CCardThumb *thumb = operator_new(sizeof(CCardThumb), 1);

    if (thumb != NULL) {
        thumb = CCardThumb_ctor(thumb);
    }
    return thumb;
}

/* Starts the effect shown when a card is set on the Duel Runner: makes a new picture of the given card and
 * restarts the three effect animations. */
void CDwhellTuneView_StartSetEffect(TuneView *self, u8 card) {
    CCardThumb *newThumb;
    CCardThumb *thumb;
    Vec3f pos;
    s32 i;

    /* remove the picture of the effect before this one */
    if (self->setThumb != NULL) {
        CCardThumb_dtor(self->setThumb, 1);
        self->setThumb = NULL;
    }
    /* new card picture at the place of layout pane 13; size 2 = medium */
    thumb = CCardThumb_New();
    CCardThumb_SetCard(thumb, card);
    memset(&pos, 0, sizeof(Vec3f));
    memcpy(&pos, &self->panes[13].pos, sizeof(Vec3f));
    CCardThumb_SetSize(thumb, 2);
    CCardThumb_SetPos(thumb, &pos);
    /* play the effect from the start */
    for (i = 0; i < 3; i++) {
        Anm_Restart(self->setEffect.anims[i]);
    }
    self->setThumb = thumb;
    self->setEffect.visible = 1;
}
