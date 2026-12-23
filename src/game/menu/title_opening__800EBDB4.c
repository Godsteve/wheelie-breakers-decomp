/* game/menu/title_opening__800EBDB4.c: COpening_Draw. Belongs to game/menu/title_opening.c, kept apart because its declarations differ from its neighbours'. */
/* 800EBDB4 size 0xD0 proven: draws 100 models plus background */
#include "wb/menu.h"

typedef struct Mtx34 { f32 m[3][4]; } Mtx34;
void *Mtx34_ctor(Mtx34 *self);
void Mtx34_SetTrans(Mtx34 *self, Vec3f *pos);
void Mtx34_Scale(Mtx34 *self, Vec3f *scale);
void Model_DrawMtx(void *model, void *layer, Mtx34 *mtx, void *option);
void Mtx34_dtor(Mtx34 *self, s32 destroy); /* Mtx34_dtor */
typedef struct Opening {
    /* 0x0 */ s32 state;
    /* 0x4 */ u8 unk4_[0x1C0];
    /* 0x1C4 */ void *models[100];
    /* 0x354 */ u8 unk354_[0x1770];
    /* 0x1AC4 */ void *skyModel;
} Opening;

extern void *g_sceneManager;
void *SceneManager_GetLayer(void *self, s32 index);
void Model_Draw(void *self, void *layer);

/* Draws the models of the current cut of the opening demo and its sky, while the demo is playing (state 4). */
void COpening_Draw(Opening *self) {
    Mtx34 mtx;
    void *layer;
    s32 i;
    s32 skyLayer;
    if (self->state == 4) {

        layer = SceneManager_GetLayer(g_sceneManager, 0xA);

        SceneManager_GetLayer(g_sceneManager, 6);
        /* models go to layer 0xA, the sky to layer 2 */
        for (i = 0; i < 100; i++) {
            if (self->models[i] != NULL) {
                Model_Draw(self->models[i], layer);
            }
        }
        skyLayer = SceneManager_GetLayer(g_sceneManager, 2);
        if (self->skyModel != NULL) {

            Mtx34_ctor(&mtx);
            Model_Draw(self->skyModel, skyLayer);
            Mtx34_dtor(&mtx, -1);
        }
    }
}
