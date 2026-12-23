/* game/menu/tune_dwhell_tune_edit_part3.c  0x800CDD80-0x800CDE7C. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"


/* 800CDD80 size 0xFC tested: opens menu archive, creates panes, models, 3 texts | live: off: 2 instead of 44 pointers, screen does not open */
#pragma push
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
extern void *gMenuData;
extern void *gTextData;
void *operator_new(u32 size, s32 heap);
void *MenuData_GetFile(void *self, s32 index);
void *G3dResource_ctor(void *self, void *file);
const char *TextData_GetText(void *self, s32 file, s32 group, s32 id);
void CDwhellTuneView_CreatePanes(TuneView *self);
void CDwhellTuneView_CreateModels(TuneView *self);

static inline void *G3dResource_NewFromMenu(s32 index) {
    void *res = operator_new(4, 1);

    if (res != NULL) {
        res = G3dResource_ctor(res, MenuData_GetFile(gMenuData, index));
    }
    return res;
}

static inline void CDwhellTuneView_LoadTexts(TuneView *self) {
    s32 files[3] = {15, 15, 15};
    s32 groups[3] = {0, 0, 0};
    s32 ids[3] = {1291, 1292, 1293};
    s32 i;

    for (i = 0; i < 3; i++) {
        self->texts[i] = TextData_GetText(gTextData, files[i], groups[i], ids[i]);
    }
}

/* Builds the Duel Runner tuning view from the menu layout file: text places first, then models, then texts. */
void CDwhellTuneView_Create(TuneView *self) {
    self->res = G3dResource_NewFromMenu(0);
    CDwhellTuneView_CreatePanes(self);
    CDwhellTuneView_CreateModels(self);
    CDwhellTuneView_LoadTexts(self);
}
#pragma pop
