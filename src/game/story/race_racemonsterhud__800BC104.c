/* game/story/race_racemonsterhud__800BC104.c: RaceMonsterHud_Draw. Belongs to game/story/race_racemonsterhud.c, kept apart because its declarations differ from its neighbours'. */
/* 800BC104 size 0x1B0 tested: draws the plate | live: off: monster panel gone */
#include "wb/story.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#define WB_VEC3_REVERSED
#include "wb/nw4r_vec3.h"
extern "C" {
typedef struct MonsterHud {
    void *gaugeData;            /* 0x000 */
    void *frameData;            /* 0x004 */
    void *digitData[2][4];      /* 0x008 */
    void *frameRes;             /* 0x028 */
    void *digitRes;             /* 0x02C */
    void *frameModel;           /* 0x030 */
    void *gaugeModel;           /* 0x034 */
    void *digitModels[2][4];    /* 0x038 */
    void *frameAnims[4];        /* 0x058 */
    void *gaugeAnims[1];        /* 0x068 */
    void *digitAnims[2][8];     /* 0x06C */
    s32 isLoaded;               /* 0x0AC */
    s32 isVisible;              /* 0x0B0 */
    VEC3 framePos;              /* 0x0B4 */
    VEC3 digitPos[2][4];        /* 0x0C0 */
    VEC3 offset;                /* 0x120 */
    VEC3 scale;                 /* 0x12C */
    f32 gauge;                  /* 0x138 */
} MonsterHud;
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

/* Draws the display over a monster: gauge, frame and the digits of both numbers, all moved to the place of the
 * monster. Nothing is drawn while it is hidden or not loaded. */
void RaceMonsterHud_Draw(MonsterHud *self) {
    if (self->isLoaded) {
        /* Layer 18. */
        void *layer = SceneManager_GetLayer(g_sceneManager, 0x12);

        if (self->isVisible) {
            Mtx34 mtx;

            Mtx34_ctor(&mtx);
            Mtx34_SetTrans(&mtx, &(self->framePos + self->offset));
            Mtx34_Scale(&mtx, &self->scale);
            Model_DrawMtx(self->gaugeModel, layer, &mtx, NULL);
            {
                VEC3 framePos;
                framePos = self->framePos + self->offset;
                /* The y value is the depth here: the frame gets a slightly different one than the gauge. */
                framePos.y += 0.25f;
                Mtx34_SetTrans(&mtx, &framePos);
            }
            Mtx34_Scale(&mtx, &self->scale);
            Model_DrawMtx(self->frameModel, layer, &mtx, NULL);
            /* Attack and defence, four digits each. */
            for (s32 i = 0; i < 2; i++) {
                for (s32 j = 0; j < 4; j++) {
                    Mtx34_SetTrans(&mtx, &(self->digitPos[i][j] + self->offset));
                    Mtx34_Scale(&mtx, &self->scale);
                    Model_DrawMtx(self->digitModels[i][j], layer, &mtx, NULL);
                }
            }
            Mtx34_dtor(&mtx, -1);
        }
    }
}
}
#pragma cplusplus reset
