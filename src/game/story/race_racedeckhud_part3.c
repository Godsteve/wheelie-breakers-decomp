/* game/story/race_racedeckhud_part3.c  0x800C6CB4-0x800C709C. File name and borders are suggestions; see docs/regions/story.md. */
#include "wb/story.h"

s32 RaceDeckHud_IsAnimEnd(void *arg0, s32 arg1);
void RaceDeckHud_Update(void *arg0);

/* 800C6CB4 size 0x74 tested: steps anims | live: off: animations stand still */
void RaceDeckHud_Update(void *arg0) {
    if (((s32) M2C_FIELD(arg0, s32 *, 0x54) != 0) && (RaceDeckHud_IsAnimEnd(arg0, 1) != 0)) {
        M2C_FIELD(arg0, s32 *, 0x54) = 0;
    }
    if (((s32) M2C_FIELD(arg0, s32 *, 0x5C) != 0) && (RaceDeckHud_IsAnimEnd(arg0, 3) != 0)) {
        M2C_FIELD(arg0, s32 *, 0x5C) = 0;
    }
}

/* 800C6D28 size 0x260 tested: draws the models | live: off: deck display gone */
#pragma push
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
typedef struct Mtx34 {
    f32 m[3][4];
} Mtx34;
void Mtx34_ctor(Mtx34 *mtx);
void Mtx34_dtor(Mtx34 *mtx, s32 flag);
void Mtx34_SetTrans(Mtx34 *mtx, const void *trans);
void Mtx34_Scale(Mtx34 *mtx, const void *scale);
void Model_DrawMtx(void *model, void *layer, Mtx34 *mtx, void *color);
typedef struct HudVec3 {
    f32 x, y, z;
} HudVec3;
extern void *g_sceneManager;
void *SceneManager_GetLayer(void *self, s32 index);

typedef struct DeckHudView {
    void *resource;       /* 0x00 */
    void *unk4[4];
    void *deckModel;      /* 0x14 */
    void *selectModel;    /* 0x18 */
    void *flashModel;     /* 0x1C */
    void *digitModels[2]; /* 0x20 */
    void *noticeModel;    /* 0x28 */
    u8 unk2C[0x20];
    s32 isVisible;        /* 0x4C */
    s32 showDeck;         /* 0x50 */
    s32 showSelect;       /* 0x54 */
    s32 showFlash;        /* 0x58 */
    s32 showNotice;       /* 0x5C */
    HudVec3 pos;         /* 0x60 */
    HudVec3 digitPos[2]; /* 0x6C */
    HudVec3 scale;       /* 0x84 */
} DeckHudView;

/* Draws the parts of the deck display that are switched on: the deck with its two digits, the flash of the
 * deck, the Full Hand warning and the large picture of the drawn card. */
void RaceDeckHud_Draw(DeckHudView *self) {
    void *layer;
    f32 height;
    s32 i;

    if (self->isVisible) {
        layer = SceneManager_GetLayer(g_sceneManager, 18);
        /* Every part that is drawn moves the next one 0.01 further, so that they do not lie in the same plane. */
        height = 0.0f;
        /* The deck and the number of cards. */
        if (self->showDeck) {
            Mtx34 mtx;

            Mtx34_ctor(&mtx);
            Mtx34_SetTrans(&mtx, &self->pos);
            Mtx34_Scale(&mtx, &self->scale);
            Model_DrawMtx(self->deckModel, layer, &mtx, NULL);
            height += 0.01f;
            for (i = 0; i < 2; i++) {
                Mtx34_SetTrans(&mtx, &self->digitPos[i]);
                Mtx34_Scale(&mtx, &self->scale);
                Model_DrawMtx(self->digitModels[i], layer, &mtx, NULL);
            }
            Mtx34_dtor(&mtx, -1);
        }
        /* The flash of the deck (states 2 and 3 of RaceDeckHud_SetState). */
        if (self->showSelect) {
            Mtx34 mtx;
            HudVec3 pos;

            Mtx34_ctor(&mtx);
            pos = self->pos;
            pos.y += height;
            Mtx34_SetTrans(&mtx, &pos);
            Mtx34_Scale(&mtx, &self->scale);
            Model_DrawMtx(self->selectModel, layer, &mtx, NULL);
            height += 0.01f;
            Mtx34_dtor(&mtx, -1);
        }
        /* The Full Hand warning (states 4 and 5). */
        if (self->showFlash) {
            Mtx34 mtx;
            HudVec3 pos;

            Mtx34_ctor(&mtx);
            pos = self->pos;
            pos.y += height;
            Mtx34_SetTrans(&mtx, &pos);
            Mtx34_Scale(&mtx, &self->scale);
            Model_DrawMtx(self->flashModel, layer, &mtx, NULL);
            height += 0.01f;
            Mtx34_dtor(&mtx, -1);
        }
        /* The large picture of the drawn card (states 6 and 7). */
        if (self->showNotice) {
            Mtx34 mtx;
            HudVec3 pos;

            Mtx34_ctor(&mtx);
            pos = self->pos;
            pos.y += height;
            Mtx34_SetTrans(&mtx, &pos);
            Mtx34_Scale(&mtx, &self->scale);
            Model_DrawMtx(self->noticeModel, layer, &mtx, NULL);
            Mtx34_dtor(&mtx, -1);
        }
    }
}
#pragma pop

/* 800C6F88 size 0x114 tested: switch 8026F098, on/off pairs for 4 parts | live: called 0..7: show/hide, flash, Full Hand, drawn card */
void *Anm_GetObj(void *anm);
void Anm_Restart(void *anm);
void Model_SetAnim(void *model, void *animObj);
typedef struct DeckHud {
    u8 unk0[0x18];
    void *deckModel;    /* 0x18 */
    void *drawModel;    /* 0x1C */
    u8 unk20[8];
    void *warningModel; /* 0x28 */
    void *deckAnim;     /* 0x2C */
    void *drawAnim;     /* 0x30 */
    u8 unk34[8];
    void *warningAnims[2]; /* 0x3C */
    u8 unk44[0xC];
    s32 visible;        /* 0x50 */
    s32 deckState;      /* 0x54 */
    s32 drawState;      /* 0x58 */
    s32 warningState;   /* 0x5C */
} DeckHud;

/* Switches the parts of the deck display on or off. Even and odd numbers form pairs: the even one hides the
 * part, the odd one shows it and restarts its animation. */
void RaceDeckHud_SetState(DeckHud *self, u32 state) {
    switch (state) {
    /* The whole deck. */
    case 0:
        self->visible = 0;
        break;
    case 1:
        self->visible = 1;
        break;
    /* Flash of the deck. */
    case 2:
        self->deckState = 0;
        break;
    case 3:
        self->deckState = 1;
        Anm_Restart(self->deckAnim);
        Model_SetAnim(self->deckModel, Anm_GetObj(self->deckAnim));
        break;
    /* Full Hand warning, although the fields are called draw. */
    case 4:
        self->drawState = 0;
        break;
    case 5:
        self->drawState = 1;
        Anm_Restart(self->drawAnim);
        Model_SetAnim(self->drawModel, Anm_GetObj(self->drawAnim));
        break;
    /* Large picture of the drawn card, although the fields are called warning. */
    case 6:
        self->warningState = 0;
        break;
    case 7:
        self->warningState = 1;
        Anm_Restart(self->warningAnims[0]);
        Model_SetAnim(self->warningModel, Anm_GetObj(self->warningAnims[0]));
        Anm_Restart(self->warningAnims[1]);
        Model_SetAnim(self->warningModel, Anm_GetObj(self->warningAnims[1]));
        break;
    }
}
