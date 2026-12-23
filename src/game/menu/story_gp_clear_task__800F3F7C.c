/* game/menu/story_gp_clear_task__800F3F7C.c: CGPClearView_Draw. Belongs to game/menu/story_gp_clear_task.c, kept apart because its declarations differ from its neighbours'. */
/* 800F3F7C size 0xF4 tested: camera setup and draw | live: off: nothing on the screen */
#include "wb/menu.h"

typedef struct Mtx34 { f32 m[3][4]; } Mtx34;
void *Mtx34_ctor(Mtx34 *self);
void Mtx34_SetTrans(Mtx34 *self, Vec3f *pos);
void Mtx34_Scale(Mtx34 *self, Vec3f *scale);
void Model_DrawMtx(void *model, void *layer, Mtx34 *mtx, void *modelScale);
void Mtx34_dtor(Mtx34 *self, s32 destroy); /* Mtx34_dtor */
typedef struct ClearView {
    /* 0x0 */ void *models[5];  /* 0: base, 1..: one per grand prix */
    /* 0x14 */ void *posModels[5];
    /* 0x28 */ void *res;
    /* 0x2C */ void *anms[4];
    /* 0x3C */ Vec3f pos[5];
    /* 0x78 */ s32 unk78;
    /* 0x7C */ s32 visible;
    /* 0x80 */ f32 scaleX;
} ClearView;

s32 GameData_GetGrandPrix(void *self);
extern void *gGameData;

/* Draws the screen of a won cup: picture 0, then the picture of the cup that was just played. Does nothing
 * while the view is hidden. layer is the scene layer the models are added to. */
void CGPClearView_Draw(ClearView *self, void *layer) {
    s32 i;

    if (self->visible) {
        for (i = 0; i < 2; i++) {
            Mtx34 mtx;
            Vec3f scale;

            Mtx34_ctor(&mtx);
            /* build the matrix from position and width scale */
            Mtx34_SetTrans(&mtx, &self->pos[i]);
            scale.x = self->scaleX;
            scale.y = 1.0f;
            scale.z = 1.0f;
            Mtx34_Scale(&mtx, &scale);
            /* second pass: cups 0-3 use pictures 1-4 */
            if (i == 0) {
                Model_DrawMtx(self->models[i], layer, &mtx, NULL);
            } else {
                Model_DrawMtx(self->models[i + GameData_GetGrandPrix(gGameData)], layer, &mtx, NULL);
            }
            Mtx34_dtor(&mtx, -1);
        }
    }
}
