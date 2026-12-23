/* game/menu/menu_card_detail_panel__8010E728.c: CCardDetailPanel_DrawCard. Belongs to game/menu/menu_card_detail_panel.c, kept apart because its declarations differ from its neighbours'. */
/* 8010E728 size 0x72C proven: card a1 < 0x7e: icons, name, stats, text */
#include "wb/menu.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#pragma use_lmw_stmw off
#define WB_VEC3_REVERSED
#include "wb/nw4r_vec3.h"
extern "C" {
struct Mtx34 {
    f32 m[3][4];
    Mtx34() {}
};
void Mtx34_ctor(Mtx34 *self);
void Mtx34_dtor(Mtx34 *self, s32 flags);
typedef struct Graphics {
    u8 unk0[0x18];
    u8 widescreen;              /* 0x18 */
} Graphics;

typedef struct CardDetailFrame {
    void *model;
    VEC3 pos;
} CardDetailFrame;

typedef struct CardDetailIcon {
    void *model;
    VEC3 pos;
    void **anims;               /* 0x10: the frame is the picture */
    s32 animCount;
    s32 unk18;
} CardDetailIcon;

typedef struct CardDetailText {
    const char *text;
    CTextPane *pane;
} CardDetailText;

typedef struct CardDetailPanel {
    void *menuData;
    void *res;
    CardDetailFrame frames[2];  /* 0x08: the second only for monsters */
    CardDetailIcon icons[3];    /* 0x28 */
    CNewMark *newMark;          /* 0x7C */
    CCardThumb *thumb;
    u8 cardId;                  /* 0x84: the card the texts were made for */
    u8 isMonster;               /* 0x85 */
    CardDetailText statTexts[3]; /* 0x88: attack, defence, speed */
    CardDetailText levelText;   /* 0xA0 */
    CardDetailText description; /* 0xA8 */
    CardDetailText name;        /* 0xB0 */
    CardDetailText abilityText; /* 0xB8 */
    const char *noMonsterText;  /* 0xC0: instead of the values of a monster */
    u8 unkC4[4];
    VEC3 newMarkOffset;         /* 0xC8 */
    VEC3 scale;                 /* 0xD4 */
} CardDetailPanel;

typedef struct CardRecord {
    u16 id;
    u16 kind;                   /* 0 monster, 1 magic, 2 trap */
    u16 index;                  /* 0x04: number in the list of its kind */
} CardRecord;

typedef struct MonsterRecord {
    u8 unk0[0xC];
    s16 level;                  /* 0x0C */
    u8 unkE[4];
    s16 icon12;                 /* 0x12 */
    s16 icon14;                 /* 0x14 */
    u8 unk16[2];
    s16 icon18;                 /* 0x18 */
} MonsterRecord;

typedef struct MagicRecord {
    u8 unk0[4];
    s16 icon;                   /* 0x04 */
} MagicRecord;

typedef struct TrapRecord {
    u8 unk0[2];
    s16 icon;                   /* 0x02 */
} TrapRecord;

extern Graphics *g_graphics;
extern void *g_sceneManager;
extern void *gCardInfo;
void *memcpy(void *dst, const void *src, u32 size);
void *memset(void *dst, s32 value, u32 size);
s32 sprintf(char *buffer, const char *format, ...);
void *operator_new(u32 size, s32 fromTail);
void *SceneManager_GetLayer(void *self, s32 index);
void SceneLayer_GetViewport(void *self, s32 *left, s32 *top, s32 *right, s32 *bottom);
void Mtx34_SetTrans(Mtx34 *self, const VEC3 *pos);
void Mtx34_Scale(Mtx34 *self, const VEC3 *scale);
void Model_DrawMtx(void *self, void *layer, Mtx34 *mtx, const VEC3 *scale);
void Model_SetAnim(void *model, void *obj);
f32 Anm_GetFrame(void *anm);
void Anm_SetFrame(void *anm, f32 frame);
void *Anm_GetObj(void *anm);
f32 CTextPane_DrawText(CTextPane *self, const char *text, s32 wrap, u32 color);
void CNewMark_SetPos(CNewMark *self, const VEC3 *pos);
void CNewMark_Draw(CNewMark *self);
CCardThumb *CCardThumb_ctor(CCardThumb *self);
CCardThumb *CCardThumb_dtor(CCardThumb *self, s32 mode);
void CCardThumb_SetCard(CCardThumb *self, u8 cardId);
void CCardThumb_SetPos(CCardThumb *self, const VEC3 *pos);
void CCardThumb_SetSize(CCardThumb *self, s32 size);
void CCardThumb_Draw(CCardThumb *self);
CardRecord *CardInfo_GetCard(void *self, s32 cardId);
MonsterRecord *CardInfo_GetMonster(void *self, s32 index);
MagicRecord *CardInfo_GetMagic(void *self, u16 index);
TrapRecord *CardInfo_GetTrap(void *self, u16 index);
const char *CardInfo_GetCardTypeLine(void *self, u32 cardId);
const char *CardInfo_GetCardName(void *self, u32 cardId);
const char *CardInfo_GetCardDescription(void *self, u32 cardId);

extern const char lbl_8025D274[]; /* "x%d" */

static inline void ShowIcon(CardDetailIcon *icon, f32 frame) {
    Anm_SetFrame(icon->anims[0], frame);
    Model_SetAnim(icon->model, Anm_GetObj(icon->anims[0]));
}

/* Draws the small card box with a card: frames, icons, texts, card picture and, if isNew is set, the NEW mark.
 * thumbPos is the place of the card picture. When the card is another one than last time, the frames, icons and
 * texts of the old card are drawn first; then the new texts and picture are prepared and the new card is drawn
 * without the NEW mark. Card ids of 126 and more draw nothing. */
void CCardDetailPanel_DrawCard(CardDetailPanel *self, u8 cardId, const VEC3 *thumbPos, s32 isNew) {
    if (cardId < 126) {
        s32 left, top, right, bottom;

        SceneLayer_GetViewport(SceneManager_GetLayer(g_sceneManager, 18), &left, &top, &right, &bottom);
        /* middle of the screen, used for the wide screen correction */
        s32 centre = (left + right) / 2;
        void *layer = SceneManager_GetLayer(g_sceneManager, 18);
        Mtx34 mtx;
        VEC3 pos;

        Mtx34_ctor(&mtx);
        for (s32 i = 0; i < 2; i++) {
            CardDetailFrame *frame = &self->frames[i];

            /* frame 1 (the level star) is only drawn for monsters */
            if (i != 1 || self->isMonster) {
                memcpy(&pos, &frame->pos, sizeof(VEC3));
                if (g_graphics->widescreen) {
                    pos.x = self->scale.x * (pos.x - (f32)centre) + (f32)centre;
                }
                Mtx34_SetTrans(&mtx, &pos);
                Mtx34_Scale(&mtx, &self->scale);
                Model_DrawMtx(frame->model, layer, &mtx, NULL);
            }
        }
        for (s32 i = 0; i < 3; i++) {
            /* the three icons with their labels */
            CardDetailIcon *icon = &self->icons[i];

            memcpy(&pos, &icon->pos, sizeof(VEC3));
            if (g_graphics->widescreen) {
                pos.x = self->scale.x * (pos.x - (f32)centre) + (f32)centre;
            }
            Mtx34_SetTrans(&mtx, &pos);
            Mtx34_Scale(&mtx, &self->scale);
            Model_DrawMtx(icon->model, layer, &mtx, NULL);
            switch (i) {
            case 0:
            case 1:
            case 2:
                /* frame 0 = empty icon, so no label */
                if (Anm_GetFrame(icon->anims[0]) > 0.0f) {
                    if (i == 2) {
                        if (self->isMonster) {
                            CTextPane_DrawText(self->statTexts[i].pane, self->statTexts[i].text, 0, -1);
                        } else {
                            CTextPane_DrawText(self->statTexts[i].pane, self->noMonsterText, 0, -1);
                        }
                    } else {
                        CTextPane_DrawText(self->statTexts[i].pane, self->statTexts[i].text, 0, -1);
                    }
                }
                break;
            }
        }
        /* type line, description and name */
        CTextPane_DrawText(self->abilityText.pane, self->abilityText.text, 0, -1);
        CTextPane_DrawText(self->description.pane, self->description.text, 1, -1);
        CTextPane_DrawText(self->name.pane, self->name.text, 0, -1);
        if (self->isMonster) {
            void *cardInfo = gCardInfo;
            CardRecord *card = CardInfo_GetCard(cardInfo, cardId);

            /* kind 0 = monster: level as text */
            if (card->kind == 0) {
                MonsterRecord *monster = CardInfo_GetMonster(cardInfo, card->index);
                char text[0x20];

                memset(text, 0, sizeof(text));
                sprintf(text, lbl_8025D274, monster->level);
                CTextPane_DrawText(self->levelText.pane, text, 0, -1);
            }
        }
        /* same card as last time: picture and NEW mark, finished */
        if (cardId == self->cardId) {
            CCardThumb_SetPos(self->thumb, thumbPos);
            CCardThumb_Draw(self->thumb);
            if (isNew) {
                memcpy(&pos, thumbPos, sizeof(VEC3));
                pos += self->newMarkOffset;
                if (g_graphics->widescreen) {
                    pos.x = self->scale.x * (pos.x - (f32)centre) + (f32)centre;
                }
                CNewMark_SetPos(self->newMark, &pos);
                CNewMark_Draw(self->newMark);
            }
            Mtx34_dtor(&mtx, -1);
            return;
        } else {
            /* another card: make its texts and pictures, then draw it */
            if (self->thumb != NULL) {
                CCardThumb_dtor(self->thumb, 1);
                self->thumb = NULL;
            }
            CCardThumb *thumb = (CCardThumb *)operator_new(0x30, 1);

            if (thumb != NULL) {
                thumb = CCardThumb_ctor(thumb);
            }
            self->thumb = thumb;
            CCardThumb_SetCard(self->thumb, cardId);
            CCardThumb_SetPos(self->thumb, thumbPos);
            CCardThumb_SetSize(self->thumb, 3);
            self->abilityText.text = NULL;

            s32 iconIds[3] = {0, 1, 2};

            for (s32 i = 0; i < 3; i++) {
                /* empty all icons, then set the ones this card has */
                ShowIcon(&self->icons[iconIds[i]], 0.0f);
            }
            self->isMonster = 0;

            void *cardInfo = gCardInfo;
            CardRecord *card = CardInfo_GetCard(cardInfo, cardId);

            if (card != NULL) {
                switch (card->kind) {
                /* monster: summon cost, attack cost and kind of attack */
                case 0: {
                    self->isMonster = 1;
                    MonsterRecord *monster = CardInfo_GetMonster(cardInfo, card->index);

                    if (monster != NULL) {
                        Anm_SetFrame(self->icons[0].anims[0], monster->icon12 + 1);
                        Model_SetAnim(self->icons[0].model, Anm_GetObj(self->icons[0].anims[0]));
                        Anm_SetFrame(self->icons[1].anims[0], monster->icon14 + 1);
                        Model_SetAnim(self->icons[1].model, Anm_GetObj(self->icons[1].anims[0]));
                        if (monster->icon18 < 4) {
                            Anm_SetFrame(self->icons[2].anims[0], monster->icon18 + 1);
                        Model_SetAnim(self->icons[2].model, Anm_GetObj(self->icons[2].anims[0]));
                        } else {
                            ShowIcon(&self->icons[2], 1.0f);
                        }
                        self->abilityText.text = CardInfo_GetCardTypeLine(cardInfo, cardId);
                    }
                    break;
                }
                /* magic: pictures from frame 5 on */
                case 1: {
                    MagicRecord *magic = CardInfo_GetMagic(gCardInfo, card->index);

                    if (magic != NULL) {
                        Anm_SetFrame(self->icons[2].anims[0], magic->icon + 5);
                    }
                    Model_SetAnim(self->icons[2].model, Anm_GetObj(self->icons[2].anims[0]));
                    break;
                }
                /* trap: pictures from frame 12 on */
                case 2: {
                    TrapRecord *trap = CardInfo_GetTrap(gCardInfo, card->index);

                    if (trap != NULL) {
                        Anm_SetFrame(self->icons[2].anims[0], trap->icon + 12);
                    }
                    Model_SetAnim(self->icons[2].model, Anm_GetObj(self->icons[2].anims[0]));
                    break;
                }
                }
            }
            /* remember the card and call this function again to draw it (without the NEW mark this time) */
            self->name.text = CardInfo_GetCardName(cardInfo, cardId);
            self->description.text = CardInfo_GetCardDescription(cardInfo, cardId);
            self->cardId = cardId;
            CCardDetailPanel_DrawCard(self, cardId, thumbPos, 0);
        }
        Mtx34_dtor(&mtx, -1);
    }
}
}
#pragma cplusplus reset
