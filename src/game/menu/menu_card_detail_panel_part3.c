/* game/menu/menu_card_detail_panel_part3.c  0x8010EE54-0x8010F0F4. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

void CCardDetailPanel_SetFramePos(CCardDetailPanel *self, s32 arg1);
void CCardDetailPanel_SetIconPos(CCardDetailPanel *self, s32 arg1);
void CCardDetailPanel_SetLabelPanes(CCardDetailPanel *self, CTextPane *first, CTextPane *second, CTextPane *third);
void CCardDetailPanel_SetLevelIconPos(CCardDetailPanel *self, s32 arg1);
void CCardDetailPanel_SetLevelPane(CCardDetailPanel *self, CTextPane *pane);
void SceneLayer_GetViewport(void *arg0, s32 *arg1, s32 *arg2, s32 *arg3, s32 *arg4);
s32 SceneManager_GetLayer(s32 *arg0, s32 arg1);
extern void *g_sceneManager;
void memcpy(u32 arg0, u32 arg1, s32 arg2);

/* 8010EE54 size 0x18 proven: +c */
void CCardDetailPanel_SetFramePos(CCardDetailPanel *self, s32 arg1) {
    if (arg1 != 0) {
        memcpy((u32) &self->framePos, (u32) arg1, 0xC);
    }
}

/* 8010EE6C size 0x68 proven: same position to three icon parts */
void CCardDetailPanel_SetIconPos(CCardDetailPanel *self, s32 arg1) {
    if (arg1 != 0) {
        memcpy((u32) &self->icons[4], (u32) arg1, 0xC);
        memcpy((u32) &self->icons[0x20], (u32) arg1, 0xC);
        memcpy((u32) &self->icons[0x3C], (u32) arg1, 0xC);
    }
}

/* 8010EED4 size 0x18 tested: live test: Repeated live in the card shop: another position moved only the small level star; the card picture stayed. By code this frame is drawn only for monsters. | was CCardDetailPanel_SetThumbPos */
void CCardDetailPanel_SetLevelIconPos(CCardDetailPanel *self, s32 arg1) {
    if (arg1 != 0) {
        memcpy((u32) &self->frame2Pos, (u32) arg1, 0xC);
    }
}

/* 8010EEEC size 0x150 tested: live test: The three panes are separate from the level, name, ability and description panes. The game's text data holds 'Summon Cost', 'Attack Cost', 'Type' side by side, which fits the reported label */
/* Sets the text panes for the labels of the three icons and moves them for a wide screen. Text data suggests
 * that the labels are "Summon Cost", "Attack Cost" and "Type". A NULL pane leaves the old one. */
void CCardDetailPanel_SetLabelPanes(CCardDetailPanel *self, CTextPane *first, CTextPane *second, CTextPane *third) {
    s32 left, top, right, bottom;
    s32 centre;

    SceneLayer_GetViewport(SceneManager_GetLayer(g_sceneManager, 18), &left, &top, &right, &bottom);
    /* middle of the screen */
    centre = (left + right) / 2;
    /* scale the distance to the middle */
    if (first != NULL) {
        first->pos.x = self->scale.x * (first->pos.x - (f32)centre) + (f32)centre;
        self->pane8C = first;
    }
    if (second != NULL) {
        second->pos.x = self->scale.x * (second->pos.x - (f32)centre) + (f32)centre;
        self->pane94 = second;
    }
    if (third != NULL) {
        third->pos.x = self->scale.x * (third->pos.x - (f32)centre) + (f32)centre;
        self->pane9C = third;
    }
}

/* 8010F03C size 0xB8 tested: live test: By code: pane +A4 is the one CCardDetailPanel_DrawCard fills with the 'x%d' text from monster->level. | was CCardDetailPanel_SetPaneA4 */
/* Sets the text pane for the level of a monster ("x4" and so on) and moves it for a wide screen. NULL leaves
 * the old pane. */
void CCardDetailPanel_SetLevelPane(CCardDetailPanel *self, CTextPane *pane) {
    s32 left, top, right, bottom;
    s32 centre;

    SceneLayer_GetViewport(SceneManager_GetLayer(g_sceneManager, 18), &left, &top, &right, &bottom);
    /* scale the distance to the middle of the screen */
    centre = (left + right) / 2;
    if (pane != NULL) {
        pane->pos.x = self->scale.x * (pane->pos.x - (f32)centre) + (f32)centre;
        self->paneA4 = pane;
    }
}
