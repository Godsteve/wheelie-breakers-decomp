/* game/menu/tune_dekki_edit_main__800D8D64.c: CDekkiEditView_dtor. Belongs to game/menu/tune_dekki_edit_main.c, kept apart because its declarations differ from its neighbours'. */
/* 800D8D64 size 0x16C tested: frees panes, anims, card list panel, buttons | live: once on leaving the editor with (object, 1), caller Main_Release; object never used again */
#include "wb/menu.h"

typedef struct EditDeckIcon {
    /* 0x00 */ void *model;
    /* 0x04 */ u8 unk4[0xC];
    /* 0x10 */ Vec3f *pos;
    /* 0x14 */ u8 visible;
} EditDeckIcon;

typedef struct EditView {
    /* 0x00 */ CCardListPanel *listPanel;
    /* 0x04 */ s32 slotCards[6];
    /* 0x1C */ void *anims[2];
    /* 0x24 */ s32 deckCount;
    /* 0x28 */ s32 stockCount;
    /* 0x2C */ EditDeckIcon *deckIcon;
    /* 0x30 */ CTextPaneSet *detailPanes;
    /* 0x34 */ CCardDetailPanel *detail;
    /* 0x38 */ u8 cursor;
    /* 0x39 */ u8 unk39[0xB];
    /* 0x44 */ const char *deckCountFormat;
    /* 0x48 */ const char *stockCountFormat;
    /* 0x4C */ Vec3f scale;
    /* 0x58 */ CButtonGuide *unk58;
    /* 0x5C */ CButtonGuide *unk5C;
    /* 0x60 */ CButtonGuide *buttonGuide;
    /* 0x64 */ void *res;
    /* 0x68 */ u8 showStock;
} EditView;
void Anm_dtor(void *self, s32 flag);
void Model_dtor(void *self, s32 flag);
void G3dResource_dtor(void *self, s32 flag);
void CardListView_dtor(CCardListPanel *self, s32 flag);
void CCardDetailPanel_dtor(CCardDetailPanel *self, s32 flag);
void *CButtonGuide_dtor(CButtonGuide *self, s32 flag);
void *CTextPaneSet_dtor(CTextPaneSet *self, s32 flag);
void __destroy_new_array(void *array, void *dtor);
void __dl__FPv(void *ptr);

/* Destructor of the view of the deck edit screen: frees the icon with its two animations, text panes, card box,
 * card list, archive and both button guides. flag > 0 also frees the object itself. */
EditView *CDekkiEditView_dtor(EditView *self, s32 flag) {
    s32 i;

    if (self != NULL) {
        /* the loops are written for several icons, but there is only one */
        for (i = 0; i < 1; i++) {
            EditDeckIcon *icon;

            switch (i) {
            case 0:
                if (self->anims[0] != NULL) {
                    Anm_dtor(self->anims[0], 1);
                    self->anims[0] = NULL;
                }
                if (self->anims[1] != NULL) {
                    Anm_dtor(self->anims[1], 1);
                    self->anims[1] = NULL;
                }
                break;
            }
            icon = (&self->deckIcon)[i];
            if (icon != NULL && icon->model != NULL) {
                Model_dtor(icon->model, 1);
                icon->model = NULL;
            }
        }
        /* text panes, card box and card list */
        if (self->detailPanes != NULL) {
            __destroy_new_array(self->detailPanes, CTextPaneSet_dtor);
            self->detailPanes = NULL;
        }
        if (self->detail != NULL) {
            CCardDetailPanel_dtor(self->detail, 1);
            self->detail = NULL;
        }
        if (self->listPanel != NULL) {
            CardListView_dtor(self->listPanel, 1);
            self->listPanel = NULL;
        }
        if (self->res != NULL) {
            G3dResource_dtor(self->res, 1);
            self->res = NULL;
        }
        /* the two button guides (for deck and trunk) */
        if (self->unk58 != NULL) {
            CButtonGuide_dtor(self->unk58, 1);
            self->unk58 = NULL;
        }
        if (self->unk5C != NULL) {
            CButtonGuide_dtor(self->unk5C, 1);
            self->unk5C = NULL;
        }
        if (flag > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}
