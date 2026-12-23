/* game/menu/menu_deck_view__800D2950.c: CDeckView_Draw. Belongs to game/menu/menu_deck_view.c, kept apart because its declarations differ from its neighbours'. */
/* 800D2950 size 0x4D0 tested: draws 25 thumbs, cursor on focused card | live: off: list and deck pictures gone */
#include "wb/menu.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#define WB_VEC3_REVERSED
#include "wb/nw4r_vec3.h"
extern "C" {
typedef struct DeckCard {
    u8 unk0[0x1FC];
    CCardThumb *thumb;          /* 0x1FC */
} DeckCard; /* size 0x200 */
typedef struct DeckPart {
    void *model;                /* 0x00 */
    Vec3f pos;                  /* 0x04 */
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
    Vec3f cursorPos;            /* 0x3328 */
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
    VEC3 scale;                 /* 0x33C4 */
    void *res;                  /* 0x33D0 */
    CButtonGuide *buttonGuide;          /* 0x33D4 */
    CButtonGuide *buttonGuide2;         /* 0x33D8 */
    CNewMark *newMarks[6];      /* 0x33DC */
} DeckView;
typedef struct Graphics {
    u8 unk0[0x18];
    u8 isWide;                  /* 0x18 */
} Graphics;
extern Graphics *g_graphics;
typedef struct Mtx34 {
    f32 m[3][4];
} Mtx34;
void Mtx34_ctor(Mtx34 *self);
void Mtx34_dtor(Mtx34 *self, s32 flag);
void Mtx34_SetTrans(Mtx34 *self, const VEC3 *trans);
void Mtx34_Scale(Mtx34 *self, const VEC3 *scale);
void Model_DrawMtx(void *model, void *layer, Mtx34 *mtx, VEC3 *scale);
extern void *g_sceneManager;
void *SceneManager_GetLayer(void *self, s32 layer);
void SceneLayer_GetViewport(void *self, s32 *x, s32 *y, s32 *width, s32 *height);
extern const VEC3 lbl_802A6C98; /* offset of the card kind mark from the card */
void *memcpy(void *dst, const void *src, u32 size);
CTextPane *CTextPaneSet_GetPane(CTextPaneSet *self, u32 index);
f32 CTextPane_DrawText(CTextPane *self, const char *text, s32 wrap, u32 color);
void CCardThumb_SetFlag1E(CCardThumb *self, u8 flag);
void CCardThumb_Draw(CCardThumb *self);
void CCardDetailPanel_DrawCard(void *self, u8 card, const Vec3f *thumbPos, s32 isNew);
void CCardDetailPanel_DrawFrame(void *self);
void CButtonGuide_SetWide(CButtonGuide *self, s32 isWide);
void CButtonGuide_Draw(CButtonGuide *self);

/* Moves an x position towards the centre of the screen when the picture is stretched. */
#define TO_WIDE(self, pos, centre) \
    if (g_graphics->isWide) { \
        (pos).x = (self)->scale.x * ((pos).x - (centre)) + (centre); \
    }

/* Draws the deck view: the 25 card pictures with the mark of the Destiny Draw card, the background parts and
 * the deck name. In card mode it adds the card cursor and the small card box, otherwise the six recipe buttons
 * and the scroll bar. */
void CDeckView_Draw(DeckView *self) {
    s32 x;
    s32 y;
    s32 width;
    s32 height;
    s32 centre;
    void *layer;
    Mtx34 mtx;

    SceneLayer_GetViewport(SceneManager_GetLayer(g_sceneManager, 0x12), &x, &y, &width, &height);
    centre = (x + width) / 2;
    layer = SceneManager_GetLayer(g_sceneManager, 0x12);
    Mtx34_ctor(&mtx);
    /* cards of the deck */
    for (s32 i = 0; i < 25; i++) {
        DeckCard *card = &self->cards[i];

        if (card != NULL && card->thumb != NULL) {
            CCardThumb_SetFlag1E(card->thumb, 0);
            /* mark on the Destiny Draw card, slightly moved */
            if (self->destinyCard != -1 && self->destinyCard == card->thumb->cardId) {
                VEC3 pos;

                memcpy(&pos, &card->thumb->pos, sizeof(pos));
                TO_WIDE(self, pos, centre)
                pos += lbl_802A6C98;
                Mtx34_SetTrans(&mtx, &pos);
                Mtx34_Scale(&mtx, &self->scale);
                Model_DrawMtx(self->kindModels[i], layer, &mtx, NULL);
            }
            CCardThumb_Draw(card->thumb);
        }
    }
    /* background parts: part 0 is left out in card mode, part 2 is only shown when unk33C0 is set */
    for (s32 i = 0; i < 3; i++) {
        if (self->unk33B8 == 1 && i == 0) {
            continue;
        }
        if (i == 2 && !self->unk33C0) {
            continue;
        }
        VEC3 pos;

        memcpy(&pos, &self->panes[i].pos, sizeof(pos));
        TO_WIDE(self, pos, centre)
        Mtx34_SetTrans(&mtx, &pos);
        Mtx34_Scale(&mtx, &self->scale);
        Model_DrawMtx(self->parts[i].model, layer, &mtx, NULL);
    }
    /* the text begins at the start of the recipe record, that is the deck name */
    CTextPane_DrawText(CTextPaneSet_GetPane(&self->panes[2], 0), (const char *)self->recipe, 0, 0xFFFFFFFF);
    if (self->unk33B8 == 1) {
        VEC3 pos;

        /* card mode: cursor on the chosen card (its place is in "mode") */
        memcpy(&pos, &self->buttonPanes[self->mode + 4].pos, sizeof(pos));
        pos.y += 1.0f;
        TO_WIDE(self, pos, centre)
        Mtx34_SetTrans(&mtx, &pos);
        Mtx34_Scale(&mtx, &self->scale);
        Model_DrawMtx(self->setModel, layer, &mtx, NULL);
        /* small box with the data of this card, or only its frame when there is no card */
        if (self->unk33BA != 0xFF) {
            CCardDetailPanel_DrawCard(self->detailPanel, self->unk33BA, &self->buttonPanes->pos, 0);
        } else {
            CCardDetailPanel_DrawFrame(self->detailPanel);
        }
        CButtonGuide_SetWide(self->buttonGuide2, g_graphics->isWide);
        CButtonGuide_Draw(self->buttonGuide2);
    } else {
        VEC3 pos;

        /* list mode: six recipe buttons */
        for (s32 i = 0; i < 6; i++) {
            memcpy(&pos, &self->panes[i + 4].pos, sizeof(pos));
            TO_WIDE(self, pos, centre)
            Mtx34_SetTrans(&mtx, &pos);
            Mtx34_Scale(&mtx, &self->scale);
            Model_DrawMtx(self->buttons[i].model, layer, &mtx, NULL);
        }
        /* scroll bar */
        memcpy(&pos, &self->panes[3].pos, sizeof(pos));
        TO_WIDE(self, pos, centre)
        Mtx34_SetTrans(&mtx, &pos);
        Mtx34_Scale(&mtx, &self->scale);
        Model_DrawMtx(self->cursorModel, layer, &mtx, NULL);
        CButtonGuide_SetWide(self->buttonGuide, g_graphics->isWide);
        CButtonGuide_Draw(self->buttonGuide);
    }
    Mtx34_dtor(&mtx, -1);
}
}
#pragma cplusplus reset
