/* game/menu/race_racer_status_hud_4p__80106804.c: RacerStatusHud4P_Draw. Belongs to game/menu/race_racer_status_hud_4p.c, kept apart because its declarations differ from its neighbours'. */
/* 80106804 size 0x114 proven: 4 panels */
#include "wb/menu.h"

typedef struct Mtx34 { f32 m[3][4]; } Mtx34;
void *SceneManager_GetLayer(void *self, s32 index);
void Mtx34_ctor(Mtx34 *mtx);
void Mtx34_SetTrans(Mtx34 *mtx, const void *trans);
void Mtx34_Scale(Mtx34 *mtx, const void *scale);
void Mtx34_dtor(Mtx34 *mtx, s32 mode);
void Model_DrawMtx(void *model, void *layer, Mtx34 *mtx, void *flag);
extern void *g_sceneManager;

/* RacerStatusHud4P: "visible" is one flag per racer */
typedef struct StatusHud4P {
    void *res;
    void *panelModels[4];
    void *rankModels[4];
    void *frameModel;
    void *panelAnims[4];
    void *rankAnims[4];
    s32 visible[4];
    s32 panelOn[4];
    s32 racerCount;
    Vec3f panelPos[4];
    Vec3f rankPos[4];
    Vec3f framePos;
    Vec3f scale;
} StatusHud4P;

/* Draws the race status display for three or four views: panel and rank of each racer, and the shared frame
 * picture if at least one panel was drawn. */
void RacerStatusHud4P_Draw(StatusHud4P *self) {
    void *layer = SceneManager_GetLayer(g_sceneManager, 18);
    Mtx34 mtx;
    s32 isDrawn;
    s32 i;

    Mtx34_ctor(&mtx);
    isDrawn = 0;
    for (i = 0; i < 4; i++) {
        /* the panel is not scaled for the wide screen, the rank is */
        if (self->visible[i] != 0 && self->panelOn[i] != 0) {
            Mtx34_SetTrans(&mtx, &self->panelPos[i]);
            Model_DrawMtx(self->panelModels[i], layer, &mtx, 0);
            Mtx34_SetTrans(&mtx, &self->rankPos[i]);
            Mtx34_Scale(&mtx, &self->scale);
            Model_DrawMtx(self->rankModels[i], layer, &mtx, 0);
            isDrawn = 1;
        }
    }
    /* shared frame picture */
    if (isDrawn) {
        Mtx34_SetTrans(&mtx, &self->framePos);
        Mtx34_Scale(&mtx, &self->scale);
        Model_DrawMtx(self->frameModel, layer, &mtx, 0);
    }
    Mtx34_dtor(&mtx, -1);
}
