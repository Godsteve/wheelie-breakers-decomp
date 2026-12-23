/* game/race2/race_hud_race_card_hud__80082268.c: RaceCardHud_Draw. Belongs to game/race2/race_hud_race_card_hud.c, kept apart because its declarations differ from its neighbours'. */
/* 80082268 size 0x778 proven: draws hand, set and notice models plus card text */
#include "wb/race2.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma inline_depth(8)
extern "C" {
typedef struct Mtx34f {
    f32 m[3][4];
} Mtx34f;
/* one text field of a layout file */
struct CTextPane {
    Vec3f pos; /* 0x0 */
    Vec3f scale; /* 0xC */
    s32 align; /* 0x18 */
    s32 fontSize; /* 0x1C */
    char name[0x40]; /* 0x20 */
    s32 nameLength; /* 0x60 */
    CTextPane();
}; /* size 0x64 */
/* RaceCardHud with the animation tables at 0x3F0 to 0x45B and the one-element notice arrays */
typedef struct CardHud {
    void *file0[6]; /* 0x0 */
    void *file18[3]; /* 0x18 */
    void *file24[1]; /* 0x24 */
    void *file28[3]; /* 0x28 */
    void *file34[3]; /* 0x34 */
    void *file40[3]; /* 0x40 */
    void *file4C[6]; /* 0x4C */
    void *file64[3]; /* 0x64 */
    void *file70; /* 0x70 */
    void *res74; /* 0x74 */
    void *res78; /* 0x78 */
    void *handModel[6]; /* 0x7C */
    void *setModel[3]; /* 0x94 */
    void *noticeModel[1]; /* 0xA0 */
    void *modelA4[3]; /* 0xA4 */
    void *modelB0[3]; /* 0xB0 */
    void *modelBC[3]; /* 0xBC */
    void *modelC8[6]; /* 0xC8 */
    void *modelE0[3]; /* 0xE0 */
    void *handOverlayModel[6]; /* 0xEC */
    void *model104[3]; /* 0x104 */
    void *model110; /* 0x110 */
    void *model114; /* 0x114 */
    Anm *handAnm[6][25]; /* 0x118 */
    Anm *setAnm[3][7]; /* 0x370 */
    Anm *noticeAnm[5]; /* 0x3C4 */
    Anm *anm3D8[3][2]; /* 0x3D8 */
    Anm *anm3F0[3][2]; /* 0x3F0 for modelB0 */
    Anm *anm408[3]; /* 0x408 for modelBC */
    Anm *anm414[6][2]; /* 0x414 for modelC8 */
    Anm *anm444[3][2]; /* 0x444 for modelE0 */
    AnmBlend *handBlend[6]; /* 0x45C */
    s32 layoutKind; /* 0x474 0 1P, 1 2P, 2 3-4P */
    s32 visible; /* 0x478 */
    s32 handState[6]; /* 0x47C */
    s32 setState[3]; /* 0x494 */
    s32 noticeState[1]; /* 0x4A0 0 none, 1 in, 2 out */
    s32 handAnmIndex[6]; /* 0x4A4 */
    u8 unk4BC[0x30];
    s32 handTimer[6]; /* 0x4EC */
    s32 handOverlayOn[6]; /* 0x504 */
    s32 unk51C[3]; /* 0x51C */
    Vec3f handPos[6]; /* 0x528 */
    Vec3f handBasePos[6]; /* 0x570 */
    Vec3f setPos[3]; /* 0x5B8 */
    Vec3f noticePos[1]; /* 0x5DC */
    Vec3f scale; /* 0x5E8 */
    Vec3f unk5F4; /* 0x5F4 */
    s32 textState; /* 0x600 */
    s32 textCard; /* 0x604 */
    s32 unk608; /* 0x608 */
    s32 unk60C; /* 0x60C */
    f32 textWait; /* 0x610 */
    f32 unk614; /* 0x614 */
    f32 textScroll; /* 0x618 */
    s32 unk61C; /* 0x61C */
    void *nameText; /* 0x620 */
    void *noticeName; /* 0x624 */
    u8 textBuf[0x200]; /* 0x628 description text built here */
    void *layout828; /* 0x828 */
    void *layout82C; /* 0x82C */
    void *layout830; /* 0x830 */
} CardHud; /* size 0x834 */
extern void *g_sceneManager;
void *SceneManager_GetLayer(void *self, s32 layer);
void Mtx34_ctor(Mtx34f *self);
void Mtx34_SetTrans(Mtx34f *self, const Vec3f *trans);
void Mtx34_Scale(Mtx34f *self, const Vec3f *scale);
void Mtx34_dtor(Mtx34f *self, s32 flags);
void Model_DrawMtx(void *model, void *layer, Mtx34f *mtx, Vec3f *scale);
void *CTextPaneSet_GetPane(void *self, u32 index);
f32 CTextPane_DrawText(void *self, const char *text, s32 wrap, u32 color);
s32 Anm_IsEnd(Anm *self);
f32 Anm_GetFrame(Anm *self);
f64 floor(f64 x);
void RaceCardHud_DrawCardText(CardHud *self, void *layer);
static inline s32 GetMaxFrame(Anm *anm) {
    return anm->maxFrame;
}
/* white, the alpha rises with the animation */
static inline u32 GetFadeInColor(f32 ratio) {
    u32 color;

    if (ratio < 0.9f) {
        u32 alpha = (u8) (s32) (f32) floor(255.0f * ratio / 0.9f);
        color = alpha | 0xFFFFFF00;
    } else {
        color = 0xFFFFFFFF;
    }
    return color;
}
static inline u32 GetFadeOutColor(f32 ratio) {
    u32 color;

    if (ratio < 1.0f) {
        u32 alpha = (u8) (s32) (f32) floor(255.0f * (1.0f - ratio));
        color = alpha | 0xFFFFFF00;
    } else {
        color = 0xFFFFFF00;
    }
    return color;
}

/* Draws the hand cards, the set cards, the notice with the card name and the card text. */
void RaceCardHud_Draw(CardHud *self) {
    if (self->visible != 0) {
        void *layer = SceneManager_GetLayer(g_sceneManager, 18);
        s32 i;

        for (s32 i = 0; i < 6; i++) {
            if (self->handState[i] != 0) {
                Mtx34f mtx;

                Mtx34_ctor(&mtx);
                Mtx34_SetTrans(&mtx, &self->handPos[i]);
                Mtx34_Scale(&mtx, &self->scale);
                if (self->handState[i] == 15) {
                    Model_DrawMtx(self->modelC8[i], layer, &mtx, NULL);
                } else {
                    Model_DrawMtx(self->handModel[i], layer, &mtx, NULL);
                }
                Mtx34_dtor(&mtx, -1);
            }
            if (self->handOverlayOn[i] != 0) {
                Mtx34f mtx;

                Mtx34_ctor(&mtx);
                Vec3f pos = self->handPos[i];
                pos.y += 0.1f;
                Mtx34_SetTrans(&mtx, &pos);
                Mtx34_Scale(&mtx, &self->scale);
                Model_DrawMtx(self->handOverlayModel[i], layer, &mtx, NULL);
                Mtx34_dtor(&mtx, -1);
            }
        }
        for (i = 0; i < 3; i++) {
            if (self->setState[i] != 0) {
                Mtx34f mtx;

                Mtx34_ctor(&mtx);
                Vec3f pos = self->setPos[i];
                Mtx34_SetTrans(&mtx, &pos);
                Mtx34_Scale(&mtx, &self->scale);
                if (self->setState[i] == 4) {
                    Model_DrawMtx(self->setModel[i], layer, &mtx, NULL);
                    pos.y += 0.25f;
                    Mtx34_SetTrans(&mtx, &pos);
                    Mtx34_Scale(&mtx, &self->scale);
                    Model_DrawMtx(self->modelA4[i], layer, &mtx, NULL);
                } else if (self->setState[i] == 5) {
                    Model_DrawMtx(self->setModel[i], layer, &mtx, NULL);
                    pos.y += 0.25f;
                    Mtx34_SetTrans(&mtx, &pos);
                    Mtx34_Scale(&mtx, &self->scale);
                    Model_DrawMtx(self->modelB0[i], layer, &mtx, NULL);
                } else if (self->setState[i] == 6) {
                    Model_DrawMtx(self->setModel[i], layer, &mtx, NULL);
                    pos.y += 0.25f;
                    Mtx34_SetTrans(&mtx, &pos);
                    Mtx34_Scale(&mtx, &self->scale);
                    Model_DrawMtx(self->modelBC[i], layer, &mtx, NULL);
                } else if (self->setState[i] == 7) {
                    Model_DrawMtx(self->modelE0[i], layer, &mtx, NULL);
                } else {
                    Model_DrawMtx(self->setModel[i], layer, &mtx, NULL);
                }
                Mtx34_dtor(&mtx, -1);
            }
            if (self->unk51C[i] != 0) {
                Mtx34f mtx;

                Mtx34_ctor(&mtx);
                Vec3f pos = self->setPos[i];
                pos.y -= 0.25f;
                Mtx34_SetTrans(&mtx, &pos);
                Mtx34_Scale(&mtx, &self->scale);
                Model_DrawMtx(self->model104[i], layer, &mtx, NULL);
                Mtx34_dtor(&mtx, -1);
            }
        }
        for (s32 i = 0; i < 1; i++) {
            if (self->noticeState[i] != 0) {
                Mtx34f mtx;

                Mtx34_ctor(&mtx);
                Mtx34_SetTrans(&mtx, &self->noticePos[i]);
                Mtx34_Scale(&mtx, &self->scale);
                Model_DrawMtx(self->noticeModel[i], layer, &mtx, NULL);
                if (self->noticeName != NULL && self->layout82C != NULL) {
                    CTextPane pane = *(CTextPane *) CTextPaneSet_GetPane(self->layout82C, 0);
                    s32 anm = 3;
                    f32 ratio;
                    u32 color;

                    if (self->noticeState[i] == 1) {
                        anm = 1;
                    }
                    if (Anm_IsEnd(self->noticeAnm[anm])) {
                        ratio = 1.0f;
                    } else {
                        ratio = Anm_GetFrame(self->noticeAnm[anm]) / GetMaxFrame(self->noticeAnm[anm]);
                    }
                    if (self->noticeState[i] == 1) {
                        color = GetFadeInColor(ratio);
                    } else {
                        color = GetFadeOutColor(ratio);
                    }
                    CTextPane_DrawText(&pane, (const char *) self->noticeName, 0, color);
                }
                Mtx34_dtor(&mtx, -1);
            }
        }
        RaceCardHud_DrawCardText(self, layer);
    }
}
}
#pragma cplusplus reset
