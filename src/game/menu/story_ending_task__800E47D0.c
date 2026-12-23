/* game/menu/story_ending_task__800E47D0.c: CStaffRoll_Draw. Belongs to game/menu/story_ending_task.c, kept apart because its declarations differ from its neighbours'. */
/* 800E47D0 size 0xA4 proven: draws StaffRoll model */
#include "wb/menu.h"

typedef struct Mtx34 { f32 m[3][4]; } Mtx34;
void *Mtx34_ctor(Mtx34 *self);
void Mtx34_SetTrans(Mtx34 *self, Vec3f *pos);
void Mtx34_Scale(Mtx34 *self, Vec3f *scale);
void Model_DrawMtx(void *model, void *layer, Mtx34 *mtx, void *option);
void Mtx34_dtor(Mtx34 *self, s32 destroy); /* Mtx34_dtor */
typedef struct StaffRoll {
    /* 0x0 */ s32 state;
    /* 0x4 */ u8 unk4_[0x24];
    /* 0x28 */ void *model;
    /* 0x2C */ void *anms[3];
    /* 0x38 */ void *res;
    /* 0x3C */ Vec3f pos;
    /* 0x48 */ Vec3f scale;
} StaffRoll;

extern void *g_sceneManager;
void *SceneManager_GetLayer(void *self, s32 index);

/* Draws the staff roll picture while it is fading in, running or fading out. */
void CStaffRoll_Draw(StaffRoll *self) {
    void *layer;

    switch (self->state) {
    case 1:
    case 2:
    case 3:
        layer = SceneManager_GetLayer(g_sceneManager, 0x12);
        if (self->model != NULL) {
            Mtx34 mtx;

            Mtx34_ctor(&mtx);
            Mtx34_SetTrans(&mtx, &self->pos);
            Mtx34_Scale(&mtx, &self->scale);
            Model_DrawMtx(self->model, layer, &mtx, NULL);
            Mtx34_dtor(&mtx, -1);
        }
        break;
    }
}
