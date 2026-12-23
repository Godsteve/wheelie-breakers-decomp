/* game/menu/tune_dwhell_tune_edit__800CE610.c: CDwhellTuneView_Draw. Belongs to game/menu/tune_dwhell_tune_edit.c, kept apart because its declarations differ from its neighbours'. */
/* 800CE610 size 0x3A0 tested: draws 9+6 models, card thumbs, reloads bike after 10 frames | live: off: runner, gauges, slots gone */
#include "wb/menu.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#define WB_VEC3_REVERSED
#include "wb/nw4r_vec3.h"
extern "C" {
typedef struct TuneViewModel {
    void *model;                /* 0x0 */
    CTextPaneSet *pane;         /* 0x4 position in the layout */
    u8 isVisible;               /* 0x8 */
} TuneViewModel; /* size 0xC */
typedef struct TuneViewPart {
    void *model;                /* 0x00 */
    CTextPaneSet *pane;         /* 0x04 */
    u8 isVisible;               /* 0x08 */
    void **anims;               /* 0x0C */
    s32 animCount;              /* 0x10 */
} TuneViewPart; /* size 0x14 */
typedef struct TuneView {
    void *res;                  /* 0x000 */
    CTextPaneSet *panes;        /* 0x004 */
    TuneViewModel models[9];    /* 0x008 */
    TuneViewPart parts[6];      /* 0x074: gauges 0 to 2, 3 set effect, 4, 5 cursor */
    CCardThumb *thumbs[5];      /* 0x0EC */
    CCardThumb *setThumb;       /* 0x100 card that is being put in */
    s32 cards[5];               /* 0x104 -1: slot is empty */
    char bikeName[0x80];        /* 0x118 */
    const char *texts[3];       /* 0x198 */
    VEC3 scale;                 /* 0x1A4 */
    CButtonGuide *buttonGuide;  /* 0x1B0 */
    void *preview;              /* 0x1B4 CRidePreview */
    u8 unk1B8[0x48];
    const char *firstName;      /* 0x200 */
    u8 cursorSlot;              /* 0x204 */
    s16 bike;                   /* 0x206 */
    s16 colour;                 /* 0x208 */
    u8 isPreviewReady;          /* 0x20A */
    u8 previewDelay;            /* 0x20B */
    CNewMark *newMark;          /* 0x20C */
    u8 isNew[16];               /* 0x210 one per bike */
} TuneView;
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
extern u8 *gGameData;
extern const VEC3 lbl_802A6C78; /* offset of the new mark from the bike name */
void *memcpy(void *dst, const void *src, u32 size);
s32 Anm_IsEnd(void *self);
CTextPane *CTextPaneSet_GetPane(CTextPaneSet *self, u32 index);
f32 CTextPane_DrawText(CTextPane *self, const char *text, s32 wrap, u32 color);
void CCardThumb_Draw(CCardThumb *self);
void CButtonGuide_Draw(CButtonGuide *self);
void CRidePreview_SetBike(void *self, s32 view, s16 bike, s16 colour);
void CRidePreview_Update(void *self);
void CRidePreview_Draw(void *self);
void CNewMark_SetPos(CNewMark *self, const VEC3 *pos);
void CNewMark_Draw(CNewMark *self);

static inline void TuneView_DrawTexts(TuneView *self) {
    for (s32 i = 0; i < 3; i++) {
        CTextPane_DrawText(CTextPaneSet_GetPane(&self->panes[1], i), self->texts[i], 0, 0xFFFFFFFF);
    }
}
/* Draws the Duel Runner tuning view: window parts, gauges, texts, cards in the slots, button guide, the 3D
 * preview and the NEW mark. */
void CDwhellTuneView_Draw(TuneView *self) {
    void *layer = SceneManager_GetLayer(g_sceneManager, 0x12);
    Mtx34 mtx;

    Mtx34_ctor(&mtx);
    /* After a change of runner the preview is asked for in frame 10 and shown after frame 30. This gives it time to load. */
    if (!self->isPreviewReady) {
        self->previewDelay++;
        if (self->previewDelay == 10) {
            CRidePreview_SetBike(self->preview, 0, self->bike, self->colour);
        } else if (self->previewDelay > 30) {
            self->isPreviewReady = 1;
        }
    }
    for (s32 i = 0; i < 9; i++) {
        TuneViewModel *model = &self->models[i];

        /* These two models are not drawn here. */
        if (i == 1 || i == 2) {
            continue;
        }
        if (model->isVisible == 1 && model->pane != NULL) {
            VEC3 pos;

            memcpy(&pos, &model->pane->pos, sizeof(pos));
            /* Pull the place towards the middle for a 16:9 picture. */
            if (g_graphics->isWide) {
                pos.x = (pos.x - 320.0f) * self->scale.x + 320.0f;
            }
            Mtx34_SetTrans(&mtx, &pos);
            Mtx34_Scale(&mtx, &self->scale);
            Model_DrawMtx(model->model, layer, &mtx, NULL);
        }
    }
    for (s32 i = 0; i < 6; i++) {
        TuneViewPart *part = &self->parts[i];

        if (part->isVisible == 1) {
            /* Part 3 is the effect of putting a card in, together with the picture of that card. It ends with its animation. */
            if (i == 3) {
                if (self->setThumb != NULL) {
                    CCardThumb_Draw(self->setThumb);
                }
                if (Anm_IsEnd(part->anims[0])) {
                    part->isVisible = 0;
                }
            }
            if (part->pane != NULL) {
                VEC3 pos;

                memcpy(&pos, &part->pane->pos, sizeof(pos));
                if (g_graphics->isWide) {
                    pos.x = (pos.x - 320.0f) * self->scale.x + 320.0f;
                }
                Mtx34_SetTrans(&mtx, &pos);
                Mtx34_Scale(&mtx, &self->scale);
                if (i == 4) {
                    /* Part 4 is left out while this byte of the game data is set. */
                    if (!gGameData[0x7B36]) {
                        Model_DrawMtx(part->model, layer, &mtx, NULL);
                    }
                } else {
                    Model_DrawMtx(part->model, layer, &mtx, NULL);
                }
            }
        }
    }
    TuneView_DrawTexts(self);
    CTextPane_DrawText(CTextPaneSet_GetPane(self->panes, 0), self->bikeName, 0, 0xFFFFFFFF);
    for (s32 i = 0; i < 5; i++) {
        if (self->thumbs[i] != NULL) {
            /* The card in the slot at the cursor is hidden while the effect runs. */
            if (self->cursorSlot == i) {
                if (!self->parts[3].isVisible) {
                    CCardThumb_Draw(self->thumbs[i]);
                }
            } else {
                CCardThumb_Draw(self->thumbs[i]);
            }
        }
    }
    CButtonGuide_Draw(self->buttonGuide);
    CRidePreview_Update(self->preview);
    if (self->isPreviewReady) {
        CRidePreview_Draw(self->preview);
    }
    /* NEW mark next to the name of the runner. */
    if (self->isNew[self->bike] && self->models[0].pane != NULL) {
        VEC3 pos = *(const VEC3 *)&self->models[0].pane->pos;

        if (g_graphics->isWide) {
            pos.x = (pos.x - 320.0f) * self->scale.x + 320.0f;
        }
        pos += lbl_802A6C78;
        CNewMark_SetPos(self->newMark, &pos);
        CNewMark_Draw(self->newMark);
    }
    Mtx34_dtor(&mtx, -1);
}
}
#pragma cplusplus reset
