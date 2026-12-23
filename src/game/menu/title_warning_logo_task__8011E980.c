/* game/menu/title_warning_logo_task__8011E980.c: CWarningLogoView_Draw. Belongs to game/menu/title_warning_logo_task.c, kept apart because its declarations differ from its neighbours'. */
/* 8011E980 size 0x74 proven: draws model */
#include "wb/menu.h"

typedef struct Mtx34 { f32 m[3][4]; } Mtx34;
void Mtx34_ctor(Mtx34 *mtx);
void Mtx34_SetTrans(Mtx34 *mtx, void *trans);
void Mtx34_dtor(Mtx34 *mtx, s32 mode);
void Model_DrawMtx(void *model, void *layer, Mtx34 *mtx, void *flag);

/* Draws the picture that says that an extension controller is required. The y value of its position is never set. */
void CWarningLogoView_Draw(void **self, void *layer) {
    f32 pos[3];
    Mtx34 mtx;

    pos[0] = 0.0f;
    pos[2] = 0.0f;
    Mtx34_ctor(&mtx);
    Mtx34_SetTrans(&mtx, pos);
    Model_DrawMtx(self[0], layer, &mtx, 0);
    Mtx34_dtor(&mtx, -1);
}
