/* game/menu/title_konami_logo_task__800E6804.c: CKonamiLogoView_Draw. Belongs to game/menu/title_konami_logo_task.c, kept apart because its declarations differ from its neighbours'. */
/* 800E6804 size 0xB0 proven: draws at 320,240 with 0.75 scale */
#include "wb/menu.h"

typedef struct Mtx34 { f32 m[3][4]; } Mtx34;
void *Mtx34_ctor(Mtx34 *self);
void Mtx34_SetTrans(Mtx34 *self, Vec3f *pos);
void Mtx34_Scale(Mtx34 *self, Vec3f *scale);
void Model_DrawMtx(void *model, void *layer, Mtx34 *mtx, void *option);
void Mtx34_dtor(Mtx34 *self, s32 destroy); /* Mtx34_dtor */
typedef struct Graphics {
    /* 0x0 */ u8 unk0_[0x18];
    /* 0x18 */ u8 isWide;
} Graphics;

extern Graphics *g_graphics;

/* Draws the KONAMI logo in the middle of the screen (320, 240); squeezed on a wide screen so that it keeps its
 * shape. The view holds only the model pointer. */
void CKonamiLogoView_Draw(void **self, void *layer) {
    Mtx34 mtx;
    Vec3f pos;
    Vec3f scale;

    pos.x = 320.0f;
    pos.z = 240.0f;
    pos.y = 0.0f;
    Mtx34_ctor(&mtx);
    Mtx34_SetTrans(&mtx, &pos);
    /* wide screen */
    if (g_graphics->isWide) {
        scale.x = 0.75f;
        scale.y = 1.0f;
        scale.z = 1.0f;
        Mtx34_Scale(&mtx, &scale);
    }
    Model_DrawMtx(*self, layer, &mtx, NULL);
    Mtx34_dtor(&mtx, -1);
}
