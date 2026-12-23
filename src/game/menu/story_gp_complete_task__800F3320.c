/* game/menu/story_gp_complete_task__800F3320.c: CGPCompleteView_Draw. Belongs to game/menu/story_gp_complete_task.c, kept apart because its declarations differ from its neighbours'. */
/* 800F3320 size 0xB0 tested: camera setup and draw | live: off: nothing on the screen */
#include "wb/menu.h"

typedef struct Mtx34 { f32 m[3][4]; } Mtx34;
void *Mtx34_ctor(Mtx34 *self);
void Mtx34_SetTrans(Mtx34 *self, Vec3f *pos);
void Mtx34_Scale(Mtx34 *self, Vec3f *scale);
void Model_DrawMtx(void *model, void *layer, Mtx34 *mtx, void *modelScale);
void Mtx34_dtor(Mtx34 *self, s32 destroy); /* Mtx34_dtor */
typedef struct CompleteView {
    /* 0x0 */ void *models[1];
    /* 0x4 */ void *posModels[1];
    /* 0x8 */ void *res;
    /* 0xC */ Vec3f pos[1];
    /* 0x18 */ u8 unk18_[0x4];
    /* 0x1C */ s32 visible;
    /* 0x20 */ f32 scaleX;
} CompleteView;

/* Draws the picture after the last cup at its place, narrower on a wide screen. Does nothing while the view is
 * hidden. layer is the scene layer it is added to. */
void CGPCompleteView_Draw(CompleteView *self, void *layer) {
    s32 i;

    if (self->visible) {
        for (i = 0; i < 1; i++) {
            Mtx34 mtx;
            Vec3f scale;

            Mtx34_ctor(&mtx);
            /* build the matrix from position and width scale */
            Mtx34_SetTrans(&mtx, &self->pos[i]);
            scale.x = self->scaleX;
            scale.y = 1.0f;
            scale.z = 1.0f;
            Mtx34_Scale(&mtx, &scale);
            Model_DrawMtx(self->models[i], layer, &mtx, NULL);
            Mtx34_dtor(&mtx, -1);
        }
    }
}
