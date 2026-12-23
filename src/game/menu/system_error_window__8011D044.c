/* game/menu/system_error_window__8011D044.c: CErrorWindow_Draw. Belongs to game/menu/system_error_window.c, kept apart because its declarations differ from its neighbours'. */
/* 8011D044 size 0x1F4 proven: window, buttons, message */
#include "wb/menu.h"

s32 SceneManager_GetLayer(s32 *arg0, s32 arg1);
typedef struct Mtx34 { f32 m[3][4]; } Mtx34;
void Mtx34_ctor(Mtx34 *mtx);
void Mtx34_SetTrans(Mtx34 *mtx, const void *trans);
void Mtx34_Scale(Mtx34 *mtx, const void *scale);
void Mtx34_dtor(Mtx34 *mtx, s32 mode);
void Model_DrawMtx(void *model, void *layer, Mtx34 *mtx, void *flag);
extern void *g_sceneManager;
CTextPane *CTextPaneSet_GetPane(CTextPaneSet *set, u32 index);
f32 CTextPane_DrawText(CTextPane *pane, const char *text, s32 wrap, u32 color);

/* Draws the error window: the window, one or two buttons with their texts, the button help and the message. */
void CErrorWindow_Draw(CErrorWindow *self) {
    void *layer = SceneManager_GetLayer(g_sceneManager, 18);
    Mtx34 mtx;
    s32 i;

    Mtx34_ctor(&mtx);
    Mtx34_SetTrans(&mtx, &self->pos[0]);
    Mtx34_Scale(&mtx, &self->scale);
    Model_DrawMtx(self->models[2], (s32)layer, &mtx, 0);
    /* a single button has its own place and text pane */
    if (self->buttonCount == 1) {
        Mtx34_SetTrans(&mtx, &self->pos[3]);
        Mtx34_Scale(&mtx, &self->scale);
        Model_DrawMtx(self->models[0], (s32)layer, &mtx, 0);
        if ((s32)self->buttonText[0] != 0) {
            CTextPane *pane = CTextPaneSet_GetPane(self->panes[3], 0);
            CTextPane_DrawText(pane, self->buttonText[0], 0, -1);
        }
        /* button help; there is one picture for one button and one for two */
        Mtx34_SetTrans(&mtx, &self->pos[4]);
        Mtx34_Scale(&mtx, &self->scale);
        Model_DrawMtx(self->models[3], (s32)layer, &mtx, 0);
    } else if (self->buttonCount == 2) {
        for (i = 0; i < 2; i++) {
            Mtx34_SetTrans(&mtx, &self->pos[i + 1]);
            Mtx34_Scale(&mtx, &self->scale);
            Model_DrawMtx(self->models[i], (s32)layer, &mtx, 0);
            if ((s32)self->buttonText[i] != 0) {
                CTextPane *pane = CTextPaneSet_GetPane(self->panes[i + 1], 0);
                CTextPane_DrawText(pane, self->buttonText[i], 0, -1);
            }
        }
        Mtx34_SetTrans(&mtx, &self->pos[4]);
        Mtx34_Scale(&mtx, &self->scale);
        Model_DrawMtx(self->models[4], (s32)layer, &mtx, 0);
    }
    if (self->message != NULL) {
        CTextPane *pane = CTextPaneSet_GetPane(self->panes[0], 0);
        CTextPane_DrawText(pane, self->message, 1, -1);
    }
    Mtx34_dtor(&mtx, -1);
}
