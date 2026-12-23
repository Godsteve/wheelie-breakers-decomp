/* game/menu/menu_card_detail_panel__8010E670.c: CCardDetailPanel_DrawFrame. Belongs to game/menu/menu_card_detail_panel.c, kept apart because its declarations differ from its neighbours'. */
/* 8010E670 size 0xB8 proven: first model only */
#include "wb/menu.h"

typedef struct Mtx34 { f32 m[3][4]; } Mtx34;
void *SceneManager_GetLayer(void *self, s32 index);
void Mtx34_ctor(Mtx34 *mtx);
void Mtx34_SetTrans(Mtx34 *mtx, const void *trans);
void Mtx34_Scale(Mtx34 *mtx, const void *scale);
void Mtx34_dtor(Mtx34 *mtx, s32 mode);
void Model_DrawMtx(void *model, void *layer, Mtx34 *mtx, void *flag);
extern void *g_sceneManager;
extern u8 *g_graphics;

/* Draws only the first frame of the small card box, without a card. */
void CCardDetailPanel_DrawFrame(CCardDetailPanel *self) {
    void *layer = SceneManager_GetLayer(g_sceneManager, 18);
    Mtx34 mtx;
    Vec3f pos;

    Mtx34_ctor(&mtx);
    memcpy(&pos, &self->framePos, sizeof(Vec3f));
    /* byte 0x18 = wide screen: move towards the middle of the screen (x = 320) */
    if (g_graphics[0x18] != 0) {
        pos.x = (pos.x - 320.0f) * self->scale.x + 320.0f;
    }
    Mtx34_SetTrans(&mtx, &pos);
    Mtx34_Scale(&mtx, &self->scale);
    Model_DrawMtx(self->frameModel, layer, &mtx, 0);
    Mtx34_dtor(&mtx, -1);
}
