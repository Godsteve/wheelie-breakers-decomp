/* game/menu/story_story_clear_b_task__800FE528.c: CStoryClearBView_Draw. Belongs to game/menu/story_story_clear_b_task.c, kept apart because its declarations differ from its neighbours'. */
/* 800FE528 size 0xA8 tested: camera setup and draw | live: off: nothing on the screen */
#include "wb/menu.h"

typedef struct { f32 m[12]; } Mtx34;

typedef struct ClearView {
    /* 0x0 */ void *models[2];
    /* 0x8 */ void *res;
    /* 0xC */ Vec3f pos[1];
    /* 0x18 */ u8 unk18_[0x4];
    /* 0x1C */ s32 modelIndex;
    /* 0x20 */ s32 visible;
    /* 0x24 */ f32 scaleX;
} ClearView;

void *Mtx34_ctor(Mtx34 *self);
void Mtx34_SetTrans(Mtx34 *self, Vec3f *pos);
void Mtx34_Scale(Mtx34 *self, Vec3f *scale);
void Model_DrawMtx(void *model, void *layer, Mtx34 *mtx, void *modelScale);
void Mtx34_dtor(Mtx34 *self, s32 destroy);

/* Draws the ending picture with Jack after Story Mode at its place, narrower on a wide screen. Does nothing
 * while the view is hidden. layer is the scene layer the model is added to. */
void CStoryClearBView_Draw(ClearView *self, void *layer) {
    Mtx34 mtx;
    Vec3f scale;

    if (self->visible) {
        Mtx34_ctor(&mtx);
        /* build the matrix from position and width scale */
        Mtx34_SetTrans(&mtx, &self->pos[self->modelIndex]);
        scale.x = self->scaleX;
        scale.y = 1.0f;
        scale.z = 1.0f;
        Mtx34_Scale(&mtx, &scale);
        Model_DrawMtx(self->models[self->modelIndex], layer, &mtx, NULL);
        Mtx34_dtor(&mtx, -1);
    }
}
