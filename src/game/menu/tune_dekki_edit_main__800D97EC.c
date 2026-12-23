/* game/menu/tune_dekki_edit_main__800D97EC.c: CDekkiEditView_Draw. Belongs to game/menu/tune_dekki_edit_main.c, kept apart because its declarations differ from its neighbours'. */
/* 800D97EC size 0x11C tested: draws count, tab, list panel, detail, buttons | live: off: list, tabs, card detail and button help vanish, only title and background stay */
#include "wb/menu.h"

typedef struct EditView {
    /* 0x00 */ CCardListPanel *listPanel;
    /* 0x04 */ s32 slotCards[8];
    /* 0x24 */ u8 unk24[8];
    /* 0x2C */ struct EditDeckIcon *deckIcon;
    /* 0x30 */ CTextPaneSet *detailPanes;
    /* 0x34 */ CCardDetailPanel *detail;
    /* 0x38 */ u8 cursor;
    /* 0x39 */ u8 unk39[0x13];
    /* 0x4C */ Vec3f scale;
    /* 0x58 */ void *unk58;
    /* 0x5C */ void *unk5C;
    /* 0x60 */ CButtonGuide *buttonGuide;
    /* 0x64 */ void *unk64;
} EditView;

typedef struct Mtx34 {
    f32 m[3][4];
} Mtx34;

typedef struct GraphicsSystem {
    /* 0x00 */ u8 unk0[0x18];
    /* 0x18 */ u8 widescreen;
} GraphicsSystem;

extern GraphicsSystem *g_graphics;
extern void *g_sceneManager;

void *memcpy(void *dst, const void *src, u32 size);
void *SceneManager_GetLayer(void *sceneManager, s32 layer);
void Mtx34_ctor(Mtx34 *mtx);
void Mtx34_dtor(Mtx34 *mtx, s32 flag);
void Mtx34_SetTrans(Mtx34 *mtx, Vec3f *trans);
void Mtx34_Scale(Mtx34 *mtx, Vec3f *scale);
void Model_DrawMtx(void *model, void *layer, Mtx34 *mtx, void *color);

typedef struct EditDeckIcon {
    /* 0x00 */ void *model;
    /* 0x04 */ u8 unk4[0xC];
    /* 0x10 */ Vec3f *pos;
    /* 0x14 */ u8 visible;
} EditDeckIcon;

void CDekkiEditView_DrawDeckCount(EditView *self);
void CCardDetailPanel_DrawCard(CCardDetailPanel *self, u8 slot, void *panes, s32 option);

/* Draws the deck edit view: card numbers, background icon, card list, the box with the data of the chosen card
 * (or only its frame) and the button guide. */
void CDekkiEditView_Draw(EditView *self) {
    void *layer = SceneManager_GetLayer(g_sceneManager, 0x12);
    Mtx34 mtx;
    Vec3f pos;
    EditDeckIcon *icon;

    Mtx34_ctor(&mtx);
    CDekkiEditView_DrawDeckCount(self);
    icon = self->deckIcon;
    if (icon->visible == 1) {
        memcpy(&pos, icon->pos, sizeof(Vec3f));
        /* wide screen: squeeze the distance from the middle (x = 320) */
        if (g_graphics->widescreen) {
            pos.x = (pos.x - 320.0f) * self->scale.x + 320.0f;
        }
        Mtx34_SetTrans(&mtx, &pos);
        Mtx34_Scale(&mtx, &self->scale);
        Model_DrawMtx(icon->model, layer, &mtx, NULL);
    }
    CCardListPanel_Draw(self->listPanel);
    /* 0xFF = no card; note that this field holds the card id here */
    if (self->cursor != 0xFF) {
        CCardDetailPanel_DrawCard(self->detail, self->cursor, &self->detailPanes[2], 0);
    } else {
        CCardDetailPanel_DrawFrame(self->detail);
    }
    if (self->buttonGuide != NULL) {
        CButtonGuide_Draw(self->buttonGuide);
    }
    Mtx34_dtor(&mtx, -1);
}
