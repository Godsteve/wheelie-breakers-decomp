/* game/menu/menu_card_detail_panel_part4.c  0x8010F1E0-0x8010F350. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

void CCardDetailPanel_SetMonsterTypePane(CCardDetailPanel *self, CTextPane *pane);
void CCardDetailPanel_SetNamePane(CCardDetailPanel *self, CTextPane *pane);
void SceneLayer_GetViewport(void *arg0, s32 *arg1, s32 *arg2, s32 *arg3, s32 *arg4);
s32 SceneManager_GetLayer(s32 *arg0, s32 arg1);
extern void *g_sceneManager;

/* 8010F1E0 size 0xB8 tested: live test: By code: pane +BC draws the type line. I looked for spell and trap cards using it too, but the text is set only for monsters and is NULL otherwise, and the spell card in the shop showed non */
/* Sets the text pane for the type line of a monster and moves it for a wide screen. NULL leaves the old pane. */
void CCardDetailPanel_SetMonsterTypePane(CCardDetailPanel *self, CTextPane *pane) {
    s32 left, top, right, bottom;
    s32 centre;

    SceneLayer_GetViewport(SceneManager_GetLayer(g_sceneManager, 18), &left, &top, &right, &bottom);
    /* scale the distance to the middle of the screen */
    centre = (left + right) / 2;
    if (pane != NULL) {
        pane->pos.x = self->scale.x * (pane->pos.x - (f32)centre) + (f32)centre;
        self->paneBC = pane;
    }
}

/* 8010F298 size 0xB8 tested: live test: Code: in all four callers it gets pane 0 of the text group, and CCardDetailPanel_DrawCard has a name text. It fits the reported live test, which I did not repeat. | was CCardDetailPanel_Set */
/* Sets the text pane for the card name and moves it for a wide screen. NULL leaves the old pane. */
void CCardDetailPanel_SetNamePane(CCardDetailPanel *self, CTextPane *pane) {
    s32 left, top, right, bottom;
    s32 centre;

    SceneLayer_GetViewport(SceneManager_GetLayer(g_sceneManager, 18), &left, &top, &right, &bottom);
    /* scale the distance to the middle of the screen */
    centre = (left + right) / 2;
    if (pane != NULL) {
        pane->pos.x = self->scale.x * (pane->pos.x - (f32)centre) + (f32)centre;
        self->paneB4 = pane;
    }
}
