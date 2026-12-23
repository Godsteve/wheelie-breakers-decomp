/* game/menu/menu_card_thumb__800D1AAC.c: CCardThumb_Draw. Belongs to game/menu/menu_card_thumb.c, kept apart because its declarations differ from its neighbours'. */
/* 800D1AAC size 0xB8 proven: trans, scale, model draw */
#include "wb/menu.h"

typedef struct Mtx34 {
    f32 m[3][4];
} Mtx34;

typedef struct GraphicsSystem {
    /* 0x00 */ u8 unk0[0x18];
    /* 0x18 */ u8 widescreen;
} GraphicsSystem;

extern GraphicsSystem *g_graphics;
extern void *g_sceneManager;

void *memcpy(void *dst, const void *src, u32 size);
void *SceneManager_GetLayer(void *sceneManager, s32 layer);
void Mtx34_ctor(Mtx34 *mtx);
void Mtx34_dtor(Mtx34 *mtx, s32 flag);
void Mtx34_SetTrans(Mtx34 *mtx, Vec3f *trans);
void Mtx34_Scale(Mtx34 *mtx, Vec3f *scale);
void Model_DrawMtx(void *model, void *layer, Mtx34 *mtx, void *color);

/* Draws the card picture at its position. */
void CCardThumb_Draw(CCardThumb *self) {
    void *layer = SceneManager_GetLayer(g_sceneManager, 0x12);
    Mtx34 mtx;
    Vec3f pos;

    Mtx34_ctor(&mtx);
    memcpy(&pos, &self->pos, sizeof(Vec3f));
    /* wide screen: squeeze the distance from the middle (x = 320) */
    if (g_graphics->widescreen) {
        pos.x = (pos.x - 320.0f) * self->scale.x + 320.0f;
    }
    Mtx34_SetTrans(&mtx, &pos);
    Mtx34_Scale(&mtx, &self->scale);
    Model_DrawMtx(self->model, layer, &mtx, NULL);
    Mtx34_dtor(&mtx, -1);
}
