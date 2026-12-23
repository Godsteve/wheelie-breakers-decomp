/* game/menu/tune_dwhell_tune_edit__800CDBB8.c: CDwhellTuneView_Release. Belongs to game/menu/tune_dwhell_tune_edit.c, kept apart because its declarations differ from its neighbours'. */
/* 800CDBB8 size 0x1C8 proven: deletes models, anims, card thumbs */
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
extern void *CTextPaneSet_dtor(void *, s32);
void __destroy_new_array(void *array, void *dtor);
void operator_delete_array(void *ptr);
void __dl__FPv(void *ptr);
void Model_dtor(void *self, s32 flag);
void Anm_dtor(void *self, s32 flag);
void G3dResource_dtor(void *self, s32 flag);
void *CRidePreview_dtor(void *self, s32 flag);
void *CButtonGuide_dtor(void *self, s32 flag);
void *CNewMark_dtor(void *self, s32 flag);
void *CCardThumb_dtor(CCardThumb *self, s32 flag);

/* TuneView with its models and parts as whole arrays */
typedef struct TuneViewAll {
    void *res;                  /* 0x000 */
    CTextPaneSet *panes;        /* 0x004 */
    TuneViewModel models[9];    /* 0x008 */
    TuneViewPart parts[6];      /* 0x074 */
    CCardThumb *thumbs[5];      /* 0x0EC */
    CCardThumb *setThumb;       /* 0x100 */
    u8 unk104[0xAC];
    void *buttonGuide;          /* 0x1B0 */
    void *preview;              /* 0x1B4 */
    u8 unk1B8[0x54];
    void *newMark;              /* 0x20C */
} TuneViewAll;

/* Frees everything the Duel Runner tuning view owns: card pictures, models, animated parts, text places, layout
 * file, preview, button guide and NEW mark. */
void CDwhellTuneView_Release(TuneViewAll *self) {
    s32 k;
    s32 i;
    s32 j;
    s32 m;

    if (self->setThumb != NULL) {
        CCardThumb_dtor(self->setThumb, 1);
        self->setThumb = NULL;
    }
    for (k = 0; k < 9; k++) {
        TuneViewModel *model = &self->models[k];

        if (model->model != NULL) {
            Model_dtor(model->model, 1);
            model->model = NULL;
        }
    }
    /* Each animated part has its own list of animations. */
    for (i = 0; i < 6; i++) {
        TuneViewPart *part = &self->parts[i];

        if (part->model != NULL) {
            Model_dtor(part->model, 1);
            part->model = NULL;
        }
        for (j = 0; j < part->animCount; j++) {
            if (part->anims[j] != NULL) {
                Anm_dtor(part->anims[j], 1);
                part->anims[j] = NULL;
            }
        }
        if (part->anims != NULL) {
            operator_delete_array(part->anims);
            part->anims = NULL;
        }
    }
    /* The cards in the five slots. */
    for (m = 0; m < 5; m++) {
        if (self->thumbs[m] != NULL) {
            CCardThumb_dtor(self->thumbs[m], 1);
            self->thumbs[m] = NULL;
        }
    }
    if (self->panes != NULL) {
        __destroy_new_array(self->panes, CTextPaneSet_dtor);
        self->panes = NULL;
    }
    if (self->res != NULL) {
        G3dResource_dtor(self->res, 1);
        self->res = NULL;
    }
    if (self->preview != NULL) {
        CRidePreview_dtor(self->preview, 1);
        self->preview = NULL;
    }
    if (self->buttonGuide != NULL) {
        CButtonGuide_dtor(self->buttonGuide, 1);
        self->buttonGuide = NULL;
    }
    if (self->newMark != NULL) {
        CNewMark_dtor(self->newMark, 1);
        self->newMark = NULL;
    }
}
