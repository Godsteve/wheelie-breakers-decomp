/* game/story/race_racenoticehud__800C4B84.c: RaceNoticeHud_Draw. Belongs to game/story/race_racenoticehud.c, kept apart because its declarations differ from its neighbours'. */
/* 800C4B84 size 0x56C tested: draws active parts | live: off: notices gone */
#include "wb/story.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/nw4r_vec3.h"
#pragma use_lmw_stmw off
extern "C" {
typedef struct RaceNoticeHud {
    u8 unk0[0x24];
    void *lineModels[11];       /* 0x024: a line of text each */
    void *countModels[2];       /* 0x050 */
    void *resultModels[2];      /* 0x058 */
    void *digitModels[6];       /* 0x060 */
    u8 unk78[0xA0];
    s32 isVisible;              /* 0x118 */
    s32 showLine[11];           /* 0x11C */
    s32 showCount[2];           /* 0x148 */
    s32 showResult;             /* 0x150 */
    s32 unk154;
    VEC3 linePos;               /* 0x158 */
    VEC3 countPos;              /* 0x164 */
    VEC3 resultPos[2];          /* 0x170 */
    VEC3 digitPos[6];           /* 0x188 */
    VEC3 scale;                 /* 0x1D0 */
} RaceNoticeHud;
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

/* Draws all race notices that are switched on. Notices that are visible at the same time get slightly different
 * depths, so that they do not lie in the same plane. */
void RaceNoticeHud_Draw(RaceNoticeHud *self) {
    if (self->isVisible) {
        void *layer = SceneManager_GetLayer(g_sceneManager, 0x12);
        Mtx34 mtx;
        VEC3 pos;
        f32 offset;

        Mtx34_ctor(&mtx);
        offset = 0.0f; /* depth offset of the next notice */
        /* The countdown lies at the base depth. */
        if (self->showLine[0]) {
            Mtx34_SetTrans(&mtx, &self->linePos);
            Mtx34_Scale(&mtx, &self->scale);
            Model_DrawMtx(self->lineModels[0], layer, &mtx, NULL);
        }
        /* Every further notice is moved by 0.05, but only by those that are really shown. */
        if (self->showLine[1]) {
            pos = self->linePos;
            pos.y += offset;
            offset += 0.05f;
            Mtx34_SetTrans(&mtx, &pos);
            Mtx34_Scale(&mtx, &self->scale);
            Model_DrawMtx(self->lineModels[1], layer, &mtx, NULL);
        }
        if (self->showLine[2]) {
            pos = self->linePos;
            pos.y += offset;
            offset += 0.05f;
            Mtx34_SetTrans(&mtx, &pos);
            Mtx34_Scale(&mtx, &self->scale);
            Model_DrawMtx(self->lineModels[2], layer, &mtx, NULL);
        }
        if (self->showLine[3]) {
            pos = self->linePos;
            pos.y += offset;
            offset += 0.05f;
            Mtx34_SetTrans(&mtx, &pos);
            Mtx34_Scale(&mtx, &self->scale);
            Model_DrawMtx(self->lineModels[3], layer, &mtx, NULL);
        }
        if (self->showLine[4]) {
            pos = self->linePos;
            pos.y += offset;
            offset += 0.05f;
            Mtx34_SetTrans(&mtx, &pos);
            Mtx34_Scale(&mtx, &self->scale);
            Model_DrawMtx(self->lineModels[4], layer, &mtx, NULL);
        }
        if (self->showLine[5]) {
            pos = self->linePos;
            pos.y += offset;
            offset += 0.05f;
            Mtx34_SetTrans(&mtx, &pos);
            Mtx34_Scale(&mtx, &self->scale);
            Model_DrawMtx(self->lineModels[5], layer, &mtx, NULL);
        }
        if (self->showLine[6]) {
            pos = self->linePos;
            pos.y += offset;
            offset += 0.05f;
            Mtx34_SetTrans(&mtx, &pos);
            Mtx34_Scale(&mtx, &self->scale);
            Model_DrawMtx(self->lineModels[6], layer, &mtx, NULL);
        }
        if (self->showLine[7]) {
            pos = self->linePos;
            pos.y += offset;
            offset += 0.05f;
            Mtx34_SetTrans(&mtx, &pos);
            Mtx34_Scale(&mtx, &self->scale);
            Model_DrawMtx(self->lineModels[7], layer, &mtx, NULL);
        }
        if (self->showLine[8]) {
            pos = self->linePos;
            pos.y += offset;
            offset += 0.05f;
            Mtx34_SetTrans(&mtx, &pos);
            Mtx34_Scale(&mtx, &self->scale);
            Model_DrawMtx(self->lineModels[8], layer, &mtx, NULL);
        }
        if (self->showLine[9]) {
            pos = self->linePos;
            pos.y += offset;
            offset += 0.05f;
            Mtx34_SetTrans(&mtx, &pos);
            Mtx34_Scale(&mtx, &self->scale);
            Model_DrawMtx(self->lineModels[9], layer, &mtx, NULL);
        }
        if (self->showLine[10]) {
            pos = self->linePos;
            pos.y += offset;
            Mtx34_SetTrans(&mtx, &pos);
            Mtx34_Scale(&mtx, &self->scale);
            Model_DrawMtx(self->lineModels[10], layer, &mtx, NULL);
        }
        /* Dark screen and red screen; they are not scaled. */
        if (self->showCount[0]) {
            Mtx34_SetTrans(&mtx, &self->countPos);
            Model_DrawMtx(self->countModels[0], layer, &mtx, NULL);
        }
        if (self->showCount[1]) {
            Mtx34_SetTrans(&mtx, &self->countPos);
            Model_DrawMtx(self->countModels[1], layer, &mtx, NULL);
        }
        /* The message with the time: two models and six digits. */
        if (self->showResult) {
            Mtx34_SetTrans(&mtx, &self->resultPos[0]);
            Mtx34_Scale(&mtx, &self->scale);
            Model_DrawMtx(self->resultModels[0], layer, &mtx, NULL);
            Mtx34_SetTrans(&mtx, &self->resultPos[1]);
            Mtx34_Scale(&mtx, &self->scale);
            Model_DrawMtx(self->resultModels[1], layer, &mtx, NULL);
            for (s32 i = 0; i < 6; i++) {
                Mtx34_SetTrans(&mtx, &self->digitPos[i]);
                Mtx34_Scale(&mtx, &self->scale);
                Model_DrawMtx(self->digitModels[i], layer, &mtx, NULL);
            }
        }
        Mtx34_dtor(&mtx, -1);
    }
}
}
#pragma cplusplus reset
