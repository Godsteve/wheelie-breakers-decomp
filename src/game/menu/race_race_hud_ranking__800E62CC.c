/* game/menu/race_race_hud_ranking__800E62CC.c: RaceRankingHud_Draw. Belongs to game/menu/race_race_hud_ranking.c, kept apart because its declarations differ from its neighbours'. */
/* 800E62CC size 0x1E8 tested: draws active slots with two texts | live: off: the list disappears */
#include "wb/menu.h"

typedef struct Mtx34 { f32 m[3][4]; } Mtx34;
void *Mtx34_ctor(Mtx34 *self);
void Mtx34_SetTrans(Mtx34 *self, Vec3f *pos);
void Mtx34_Scale(Mtx34 *self, Vec3f *scale);
void Model_DrawMtx(void *model, void *layer, Mtx34 *mtx, void *option);
void Mtx34_dtor(Mtx34 *self, s32 destroy); /* Mtx34_dtor */
typedef struct RankingHud {
    /* 0x0 */ u8 unk0_[0x44];
    /* 0x44 */ void *frameModel;
    /* 0x48 */ void *baseModel;
    /* 0x4C */ void *models[2][8];
    /* 0x8C */ void *anms[2][8][8];
    /* 0x28C */ void *blends[2][8];
    /* 0x2CC */ s32 state;
    /* 0x2D0 */ s32 nextState;
    /* 0x2D4 */ s32 slotUsed[8];
    /* 0x2F4 */ s32 slotState[8];  /* 1: entry animation runs */
    /* 0x314 */ s32 slotStyle[8];
    /* 0x334 */ u8 unk334_[0x44];
    /* 0x378 */ s32 visible;
    /* 0x37C */ s32 frameVisible;
    /* 0x380 */ s32 baseVisible;
    /* 0x384 */ u8 unk384_[0x4];
    /* 0x388 */ Vec3f framePos;
    /* 0x394 */ Vec3f basePos;
    /* 0x3A0 */ Vec3f slotPos[8];
    /* 0x400 */ Vec3f scale;
    /* 0x40C */ const char *slotName[8];
    /* 0x42C */ const char *slotTime[8];
    /* 0x44C */ u8 unk44C_[0x80];
    /* 0x4CC */ CTextPaneSet *framePanes;
    /* 0x4D0 */ CTextPaneSet *basePanes;
    /* 0x4D4 */ CTextPaneSet *slotPanes[8];
} RankingHud;

extern void *g_sceneManager;
void *SceneManager_GetLayer(void *self, s32 index);
s32 Anm_IsEnd(void *self);
CTextPane *CTextPaneSet_GetPane(CTextPaneSet *self, s32 index);
f32 CTextPane_DrawText(CTextPane *self, const char *text, s32 wrap, u32 color);

/* Draws the ranking display: the places in use with their names, and in story races the two name plates. */
void RaceRankingHud_Draw(RankingHud *self) {
    s32 isEnd;
    void *layer;
    s32 i;
    Mtx34 mtx;

    if (self->visible) {

        layer = SceneManager_GetLayer(g_sceneManager, 0x12);
        Mtx34_ctor(&mtx);
        if (self->state != 0) {
            for (i = 0; i < 8; i++) {
                /* model of this place, from one of the two sets (style) */
                if (self->slotState[i] && self->slotUsed[i]) {
                    Mtx34_SetTrans(&mtx, &self->slotPos[i]);
                    Mtx34_Scale(&mtx, &self->scale);
                    Model_DrawMtx(self->models[self->slotStyle[i]][i], layer, &mtx, NULL);
                    if (self->slotState[i] == 1) {

                        /* the texts appear only when the slide-in animation has ended */
                        isEnd = 1;
                        switch (self->slotState[i]) {
                        case 1:
                            isEnd = Anm_IsEnd(*(&self->anms[self->slotStyle[i]][0][0] + i * 8));
                            break;
                        }
                        if (isEnd) {
                            CTextPane_DrawText(CTextPaneSet_GetPane(self->slotPanes[i], 0), self->slotName[i], 0, -1);
                            CTextPane_DrawText(CTextPaneSet_GetPane(self->slotPanes[i], 1), self->slotTime[i], 0, -1);
                        }
                    }
                }
            }
        }
        /* first plate with name 0 */
        if (self->frameVisible) {
            Mtx34_SetTrans(&mtx, &self->framePos);
            Model_DrawMtx(self->frameModel, layer, &mtx, NULL);
            CTextPane_DrawText(CTextPaneSet_GetPane(self->framePanes, 0), self->slotName[0], 0, -1);
        }
        /* second plate with name 1 */
        if (self->baseVisible) {
            Mtx34_SetTrans(&mtx, &self->basePos);
            Model_DrawMtx(self->baseModel, layer, &mtx, NULL);
            CTextPane_DrawText(CTextPaneSet_GetPane(self->basePanes, 0), self->slotName[1], 0, -1);
        }
        Mtx34_dtor(&mtx, -1);
    }
}
