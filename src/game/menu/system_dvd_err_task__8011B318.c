/* game/menu/system_dvd_err_task__8011B318.c: CDVDErrTask_Draw. Belongs to game/menu/system_dvd_err_task.c, kept apart because its declarations differ from its neighbours'. */
/* 8011B318 size 0x8C proven: vtable slot +68 of RTTI class CDVDErrTask */
#include "wb/menu.h"

typedef struct Mtx34 { f32 m[3][4]; } Mtx34;
void *SceneManager_GetLayer(void *self, s32 index);
void Mtx34_ctor(Mtx34 *mtx);
void Mtx34_SetTrans(Mtx34 *mtx, const void *trans);
void Mtx34_Scale(Mtx34 *mtx, const void *scale);
void Mtx34_dtor(Mtx34 *mtx, s32 mode);
void Model_DrawMtx(void *model, void *layer, Mtx34 *mtx, void *flag);
extern void *g_sceneManager;

typedef struct CDVDErrTask {
    CLwTask base;
    s32 errorKind;      /* 0 none, 1 and 2 choose the picture */
    void *models[2];
    Mtx34 mtx;
    u8 unk50[7];
    u8 visible;
} CDVDErrTask;

/* Draws the picture for the present disc error on layer 19, if there is one. errorKind 1 and 2 choose the
 * picture. */
s32 CDVDErrTask_Draw(CDVDErrTask *self) {
    if (self->errorKind != 0 && self->visible) {
        void *layer = SceneManager_GetLayer(g_sceneManager, 19);
        if (self->errorKind == 1) {
            Model_DrawMtx(self->models[0], layer, &self->mtx, 0);
        } else if (self->errorKind == 2) {
            Model_DrawMtx(self->models[1], layer, &self->mtx, 0);
        }
    }
    return 0;
}
