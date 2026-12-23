/* game/menu/menu_card_info_window__800CFC48.c: CCardInfoWindow_DrawText. Belongs to game/menu/menu_card_info_window.c, kept apart because its declarations differ from its neighbours'. */
/* 800CFC48 size 0x35C tested: name, description and stats of the card | live: off: texts gone, frames stay */
#include "wb/menu.h"

#pragma cplusplus on
#pragma use_lmw_stmw off
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/nw4r_vec3.h"
extern "C" {
typedef struct CardRecord {
    u16 id;                     /* 0x0 */
    u16 kind;                   /* 0x2 0 monster, 1 and 2 other cards */
    u16 monster;                /* 0x4 */
} CardRecord;
typedef struct MonsterRecord {
    u8 unk0[8];
    s16 attack;                 /* 0x8 */
    s16 defence;                /* 0xA */
    s16 level;                  /* 0xC */
} MonsterRecord;
typedef struct WindowModel {
    void *model;                /* 0x00 */
    VEC3 pos;                   /* 0x04 */
    u8 isVisible;               /* 0x10 */
} WindowModel; /* size 0x14 */
typedef struct WindowPart {
    void *model;                /* 0x00 */
    VEC3 pos;                   /* 0x04 */
    u8 isVisible;               /* 0x10 */
    struct Anm **anims;                /* 0x14 */
    s32 animCount;              /* 0x18 */
} WindowPart; /* size 0x1C */
typedef struct CardInfoWindow {
    WindowModel models[3];      /* 0x000 */
    CCardThumb *thumbs[126];    /* 0x03C one picture per card */
    CCardThumb *thumb;          /* 0x234 the shown card */
    const CardRecord *card;     /* 0x238 */
    s32 unk23C;
    const char *title;          /* 0x240 */
    u8 unk244;
    u8 isLoaded;                /* 0x245 */
    CTextPaneSet *panes;        /* 0x248 name, effect, status values, picture */
    WindowPart parts[3];        /* 0x24C one mark per status value; the last one also marks a trap */
    CTextPaneSet *textPane;     /* 0x2A0 */
    const char *texts[4];       /* 0x2A4 */
    VEC3 scale;                 /* 0x2B4 */
    CButtonGuide *buttonGuide;  /* 0x2C0 */
    CTextPaneSet *guidePane;    /* 0x2C4 */
    CNewMark *newMark;          /* 0x2C8 */
    u8 isNew;                   /* 0x2CC */
    void *res;                  /* 0x2D0 */
} CardInfoWindow;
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
extern void *gCardInfo;
extern const char lbl_80256F88[]; /* 0x16 "%d", 0x1B "ATK %d", 0x22 "DEF %d" */
void *memcpy(void *dst, const void *src, u32 size);
void *memset(void *dst, s32 value, u32 size);
int sprintf(char *dst, const char *format, ...);
CTextPane *CTextPaneSet_GetPane(CTextPaneSet *self, u32 index);
f32 CTextPane_DrawText(CTextPane *self, const char *text, s32 wrap, u32 color);
const char *CardInfo_GetCardDetailName(void *self, s32 card);
const char *CardInfo_GetCardDetailTypeLine(void *self, s32 card);
const char *CardInfo_GetCardDetailDescription(void *self, s32 card);
MonsterRecord *CardInfo_GetMonster(void *self, s32 index);

static inline void *CardInfo_Get(void) { return gCardInfo; }
/* Draws the texts of the shown card, and the marks that belong to its kind. */
void CCardInfoWindow_DrawText(CardInfoWindow *self) {
    void *cardInfo = CardInfo_Get();

    if (self->card == NULL) {
        return;
    }
    CTextPane *namePane = CTextPaneSet_GetPane(&self->panes[0], 0);
    CTextPane_DrawText(namePane, CardInfo_GetCardDetailName(cardInfo, self->card->id), 0, 0xFFFFFFFF);
    CTextPane *effectPane = CTextPaneSet_GetPane(&self->panes[0], 1);
    CTextPane_DrawText(effectPane, CardInfo_GetCardDetailTypeLine(cardInfo, self->card->id), 0, 0xFFFFFFFF);
    CTextPane *kindPane = CTextPaneSet_GetPane(&self->panes[1], 2);
    CTextPane_DrawText(kindPane, CardInfo_GetCardDetailDescription(cardInfo, self->card->id), 1, 0xFFFFFFFF);

    switch (self->card->kind) {
    case 0: {
        void *layer = SceneManager_GetLayer(g_sceneManager, 0x12);
        Mtx34 mtx;

        Mtx34_ctor(&mtx);
        for (s32 i = 0; i < 3; i++) {
            WindowPart *part = &self->parts[i];
            VEC3 pos;

            memcpy(&pos, &part->pos, sizeof(VEC3));
            if (g_graphics->isWide) {
                pos.x = (pos.x - 320.0f) * self->scale.x + 320.0f;
            }
            Mtx34_SetTrans(&mtx, &pos);
            Mtx34_Scale(&mtx, &self->scale);
            Model_DrawMtx(part->model, layer, &mtx, NULL);
            CTextPane_DrawText(CTextPaneSet_GetPane(self->textPane, i), self->texts[i], 0, 0xFFFFFFFF);
        }
        MonsterRecord *monster = CardInfo_GetMonster(cardInfo, self->card->monster);
        char text[0x20];

        memset(text, 0, sizeof(text));
        sprintf(text, lbl_80256F88 + 0x16, monster->level);
        CTextPane_DrawText(CTextPaneSet_GetPane(&self->panes[0], 2), text, 0, 0xFFFFFFFF);
        memset(text, 0, sizeof(text));
        sprintf(text, lbl_80256F88 + 0x1B, monster->attack);
        CTextPane_DrawText(CTextPaneSet_GetPane(&self->panes[1], 1), text, 0, 0xFFFFFFFF);
        memset(text, 0, sizeof(text));
        sprintf(text, lbl_80256F88 + 0x22, monster->defence);
        CTextPane_DrawText(CTextPaneSet_GetPane(&self->panes[1], 0), text, 0, 0xFFFFFFFF);
        Mtx34_dtor(&mtx, -1);
        break;
    }
    case 1:
    case 2: {
        Mtx34 mtx;
        VEC3 pos;

        Mtx34_ctor(&mtx);
        memcpy(&pos, &self->parts[2].pos, sizeof(VEC3));
        if (g_graphics->isWide) {
            pos.x = (pos.x - 320.0f) * self->scale.x + 320.0f;
        }
        Mtx34_SetTrans(&mtx, &pos);
        Mtx34_Scale(&mtx, &self->scale);
        Model_DrawMtx(self->parts[2].model, SceneManager_GetLayer(g_sceneManager, 0x12), &mtx, NULL);
        CTextPane_DrawText(CTextPaneSet_GetPane(self->textPane, 2), self->texts[3], 0, 0xFFFFFFFF);
        Mtx34_dtor(&mtx, -1);
        break;
    }
    }
}
}
#pragma cplusplus reset
