/* game/menu/menu_card_detail_panel__8010F0F4.c: CCardDetailPanel_SetDescriptionPane. Belongs to game/menu/menu_card_detail_panel.c, kept apart because its declarations differ from its neighbours'. */
/* 8010F0F4 size 0xEC tested: live test: Code: in all four callers it gets pane 1 of the text group, and CCardDetailPanel_DrawCard has a description text. It fits the reported live test, which I did not repeat. | was CCardDetailPa */
#include "wb/menu.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/nw4r_vec3.h"
extern "C" {
extern void *g_sceneManager;
void *SceneManager_GetLayer(void *manager, s32 layer);
void SceneLayer_GetViewport(void *layer, s32 *x, s32 *y, s32 *width, s32 *height);

typedef struct TextPane {
    VEC3 pos;
    VEC3 scale;                 /* 0x0C */
} TextPane;

typedef struct CardDetailPanel {
    u8 unk0[0xAC];
    TextPane *acPane;           /* 0xAC */
    u8 unkB0[0x24];
    f32 scale;                  /* 0xD4 */
} CardDetailPanel;

/* Sets the text pane for the card description, moves it for a wide screen and makes its text narrower too. NULL
 * leaves the old pane. */
void CCardDetailPanel_SetDescriptionPane(CardDetailPanel *self, TextPane *pane) {
    s32 x;
    s32 y;
    s32 width;
    s32 height;
    s32 center;

    SceneLayer_GetViewport(SceneManager_GetLayer(g_sceneManager, 0x12), &x, &y, &width, &height);
    /* scale the distance to the middle of the screen */
    center = (x + width) / 2;
    if (pane != NULL) {
        pane->pos.x = self->scale * (pane->pos.x - center) + center;
        pane->scale = pane->scale * self->scale;
        self->acPane = pane;
    }
}
}
#pragma cplusplus reset
