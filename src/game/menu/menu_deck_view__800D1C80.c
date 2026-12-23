/* game/menu/menu_deck_view__800D1C80.c: CDeckView_dtor. Belongs to game/menu/menu_deck_view.c, kept apart because its declarations differ from its neighbours'. */
/* 800D1C80 size 0x29C tested: deletes 25 thumbs, 6 buttons, models | live: off: the 15 card pictures are not freed on leaving */
#include "wb/menu.h"

#pragma cplusplus on
extern "C" {
typedef struct DeckCard {
    u8 unk0[0x1FC];
    CCardThumb *thumb;          /* 0x1FC */
} DeckCard; /* size 0x200 */
typedef struct DeckPart {
    void *model;
    u8 unk4[0xC];
} DeckPart; /* size 0x10 */
typedef struct DeckButton {
    void *model;                /* 0x00 */
    Vec3f pos;                  /* 0x04 */
    void *anims[6];             /* 0x10 */
} DeckButton; /* size 0x28 */
typedef struct DeckView {
    void *menuData;             /* 0x0000 */
    DeckCard cards[25];         /* 0x0004 */
    DeckButton buttons[6];      /* 0x3204 */
    DeckPart parts[3];          /* 0x32F4 */
    void *cursorModel;          /* 0x3324 */
    u8 unk3328[0xC];
    void *cursorAnim;           /* 0x3334 */
    void *setModel;             /* 0x3338 */
    void *setAnim;              /* 0x333C */
    void *kindModels[25];       /* 0x3340 */
    CTextPaneSet *panes;        /* 0x33A4 */
    CTextPaneSet *buttonPanes;  /* 0x33A8 */
    s32 unk33AC;
    s32 unk33B0;
    void *detailPanel;          /* 0x33B4 */
    u8 unk33B8;
    u8 mode;                    /* 0x33B9 */
    u8 unk33BA;
    u8 selectedButton;          /* 0x33BB */
    void *recipe;               /* 0x33BC */
    u8 unk33C0;
    s16 destinyCard;            /* 0x33C2 */
    Vec3f scale;                /* 0x33C4 */
    void *res;                  /* 0x33D0 */
    void *buttonGuide;          /* 0x33D4 */
    void *buttonGuide2;         /* 0x33D8 */
    void *newMarks[6];          /* 0x33DC */
} DeckView;
void *CTextPaneSet_dtor(CTextPaneSet *self, s32 flag);
void __destroy_new_array(void *array, void *dtor);
void operator_delete_array(void *ptr);
void __dl__FPv(void *ptr);
void *Model_dtor(void *self, s32 flag);
void *Anm_dtor(void *self, s32 flag);
void *G3dResource_dtor(void *self, s32 flag);
void *CButtonGuide_dtor(void *self, s32 flag);
void *CNewMark_dtor(void *self, s32 flag);
void CCardDetailPanel_dtor(void *self, s32 flag);
void *CCardThumb_dtor(CCardThumb *self, s32 flag);

/* Destructor of the deck view: frees the card pictures, the six buttons, all other models and text panes, the
 * detail panel and the button guides. flag > 0 also frees the object itself. */
DeckView *CDeckView_dtor(DeckView *self, s32 flag) {
    if (self != NULL) {
        /* pictures of the up to 25 cards of the deck */
        for (s32 k = 0; k < 25; k++) {
            DeckCard *card = &self->cards[k];

            if (card->thumb != NULL) {
                CCardThumb_dtor(card->thumb, 1);
                card->thumb = NULL;
            }
        }
        /* six recipe buttons with six animations each */
        for (s32 i = 0; i < 6; i++) {
            DeckButton *button = &self->buttons[i];

            if (button->model != NULL) {
                Model_dtor(button->model, 1);
                button->model = NULL;
            }
            for (s32 j = 0; j < 6; j++) {
                if (button->anims[j] != NULL) {
                    Anm_dtor(button->anims[j], 1);
                    button->anims[j] = NULL;
                }
            }
        }
        /* three background parts */
        for (s32 m = 0; m < 3; m++) {
            DeckPart *part = &self->parts[m];

            if (part->model != NULL) {
                Model_dtor(part->model, 1);
                part->model = NULL;
            }
        }
        /* card cursor model */
        if (self->setModel != NULL) {
            Model_dtor(self->setModel, 1);
            self->setModel = NULL;
        }
        if (self->setAnim != NULL) {
            Anm_dtor(self->setAnim, 1);
            self->setAnim = NULL;
        }
        for (s32 m = 0; m < 6; m++) {
            /* NEW marks of the six buttons */
            if (self->newMarks[m] != NULL) {
                CNewMark_dtor(self->newMarks[m], 1);
                self->newMarks[m] = NULL;
            }
        }
        for (s32 m = 0; m < 25; m++) {
            /* one mark model for each card place */
            if (self->kindModels[m] != NULL) {
                Model_dtor(self->kindModels[m], 1);
                self->kindModels[m] = NULL;
            }
        }
        /* text panes */
        if (self->panes != NULL) {
            __destroy_new_array(self->panes, (void *)CTextPaneSet_dtor);
            self->panes = NULL;
        }
        if (self->buttonPanes != NULL) {
            __destroy_new_array(self->buttonPanes, (void *)CTextPaneSet_dtor);
            self->buttonPanes = NULL;
        }
        /* scroll bar model and its animation */
        if (self->cursorModel != NULL) {
            Model_dtor(self->cursorModel, 1);
            self->cursorModel = NULL;
        }
        if (self->cursorAnim != NULL) {
            Anm_dtor(self->cursorAnim, 1);
            self->cursorAnim = NULL;
        }
        if (self->res != NULL) {
            G3dResource_dtor(self->res, 1);
            self->res = NULL;
        }
        /* small card box and the two button guides */
        if (self->detailPanel != NULL) {
            CCardDetailPanel_dtor(self->detailPanel, 1);
            self->detailPanel = NULL;
        }
        if (self->buttonGuide != NULL) {
            CButtonGuide_dtor(self->buttonGuide, 1);
            self->buttonGuide = NULL;
        }
        if (self->buttonGuide2 != NULL) {
            CButtonGuide_dtor(self->buttonGuide2, 1);
            self->buttonGuide2 = NULL;
        }
        if (flag > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}
}
#pragma cplusplus reset
