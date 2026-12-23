/* game/menu/menu_button_guide_part2.c  0x80118C08-0x80118CE4. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

void CButtonGuide_SetPos(CButtonGuide *self, const Vec3f *pos);
void memcpy(u32 arg0, u32 arg1, s32 arg2);

/* 80118C08 size 0xD0 proven: picks Remote or Nunchuk model of pad +18 */
typedef struct Mtx34 { f32 m[3][4]; } Mtx34;
void *SceneManager_GetLayer(void *self, s32 index);
void Mtx34_ctor(Mtx34 *mtx);
void Mtx34_SetTrans(Mtx34 *mtx, const void *trans);
void Mtx34_Scale(Mtx34 *mtx, const void *scale);
void Mtx34_dtor(Mtx34 *mtx, s32 mode);
void Model_DrawMtx(void *model, void *layer, Mtx34 *mtx, void *flag);
extern void *g_sceneManager;
extern void *g_padManager;

/* Draws the button help. The picture follows the controller that is plugged in now; without one the last
 * picture stays. */
void CButtonGuide_Draw(CButtonGuide *self) {
    void *layer = SceneManager_GetLayer(g_sceneManager, 18);
    void *pads;
    Mtx34 mtx;

    Mtx34_ctor(&mtx);
    Mtx34_SetTrans(&mtx, &self->pos);
    Mtx34_Scale(&mtx, &self->scale);
    pads = g_padManager;
    /* 1 is the picture for the Classic Controller, 0 the one for the Nunchuk */
    if (Pad_HasClassic(pads, self->pad)) {
        self->modelIndex = 1;
    } else if (Pad_HasNunchuk(pads, self->pad)) {
        self->modelIndex = 0;
    }
    Model_DrawMtx(self->models[self->modelIndex], layer, &mtx, 0);
    Mtx34_dtor(&mtx, -1);
}

/* 80118CD8 size 0xC proven: copies vec3 to +8 */
/* Sets the place of the button help. */
void CButtonGuide_SetPos(CButtonGuide *self, const Vec3f *pos) {
    memcpy(&self->pos, pos, sizeof(Vec3f));
}
