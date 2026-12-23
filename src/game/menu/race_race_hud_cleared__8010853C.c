/* game/menu/race_race_hud_cleared__8010853C.c: RaceClearedHud_Draw. Belongs to game/menu/race_race_hud_cleared.c, kept apart because its declarations differ from its neighbours'. */
/* 8010853C size 0xA8 proven: model and text */
#include "wb/menu.h"

s32 CTextPaneSet_GetPane(CTextPaneSet *self, u32 arg1);
typedef struct Mtx34 { f32 m[3][4]; } Mtx34;
void *SceneManager_GetLayer(void *self, s32 index);
void Mtx34_ctor(Mtx34 *mtx);
void Mtx34_SetTrans(Mtx34 *mtx, void *trans);
void Mtx34_dtor(Mtx34 *mtx, s32 mode);
void Model_DrawMtx(void *model, void *layer, Mtx34 *mtx, void *flag);
extern void *g_sceneManager;

typedef struct RaceClearedHud {
    s32 loaded;
    s32 state; /* 0 hidden, 1 shown, 2 finished */
    void *model;
    f32 timer;
    char *text;
    CTextPaneSet *panes;
} RaceClearedHud;

/* Draws the "Cleared" picture and its text while it is shown (state 1). */
void RaceClearedHud_Draw(RaceClearedHud *self) {
    if (self->loaded) {
        void *layer = SceneManager_GetLayer(g_sceneManager, 18);
        if (self->state == 1) {
            Mtx34 mtx;
            Mtx34_ctor(&mtx);
            Mtx34_SetTrans(&mtx, &self->panes->pos);
            Model_DrawMtx(self->model, layer, &mtx, 0);
            CTextPane_DrawText(CTextPaneSet_GetPane(self->panes, 0), self->text, 0, -1);
            Mtx34_dtor(&mtx, -1);
        }
    }
}
