/* game/menu/menu_new_mark_part2.c  0x8011B610-0x8011B820. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

void *Anm_dtor(void *arg0, s32 arg1);
void CNewMark_Release(CNewMark *self);
void CNewMark_SetPos(CNewMark *self, s32 arg1);
void CNewMark_SetScale(CNewMark *self, s32 arg1);
void CNewMark_SetWide(CNewMark *self, s32 isWide);
s32 *G3dResource_dtor(s32 *arg0, s32 arg1);
void *Model_dtor(void *arg0, s32 arg1);
void memcpy(u32 arg0, u32 arg1, s32 arg2);
void operator_delete_array(s32 arg0);

/* 8011B610 size 0xE4 proven: frees model, anims, Res */
/* Frees the model, the animations and the model file of the NEW mark. */
void CNewMark_Release(CNewMark *self) {
    s32 i;

    if (self->model != NULL) {
        Model_dtor(self->model, 1);
        self->model = NULL;
    }
    if (self->anims != NULL) {
        for (i = 0; i < self->animCount; i++) {
            if ((s32)self->anims[i] != 0) {
                Anm_dtor(self->anims[i], 1);
                self->anims[i] = NULL;
            }
        }
        if (self->anims != NULL) {
            operator_delete_array(self->anims);
            self->anims = NULL;
        }
    }
    if (self->res != NULL) {
        G3dResource_dtor(self->res, 1);
        self->res = NULL;
    }
}

/* 8011B6F4 size 0x18 proven: vec3 +c */
void CNewMark_SetPos(CNewMark *self, s32 arg1) {
    if (arg1 != 0) {
        memcpy((u32) &self->pos, (u32) arg1, 0xC);
    }
}

/* 8011B70C size 0x34 proven: x scale 0.75 or 1 */
/* Sets the size of the NEW mark: 3/4 as wide in widescreen, else normal. */
void CNewMark_SetWide(CNewMark *self, s32 isWide) {
    Vec3f *scale = &self->scale;

    if (isWide) {
        f32 width = 0.75f;
        scale->z = 1.0f;
        scale->x = width;
        scale->y = 1.0f;
    } else {
        scale->x = scale->y = scale->z = 1.0f;
    }
}

/* 8011B740 size 0x18 tested: live test: By code: CNewMark_Draw multiplies the vector into the drawing scale and never adds it to the position. The callers pass 0.7 in each direction. | was CNewMark_SetOffset */
void CNewMark_SetScale(CNewMark *self, s32 arg1) {
    if (arg1 != 0) {
        memcpy((u32) &self->offset, (u32) arg1, 0xC);
    }
}

/* 8011B758 size 0xC8 proven: model at +c plus +18 */
typedef struct Mtx34 { f32 m[3][4]; } Mtx34;
void *SceneManager_GetLayer(void *self, s32 index);
void Mtx34_ctor(Mtx34 *mtx);
void Mtx34_SetTrans(Mtx34 *mtx, const void *trans);
void Mtx34_Scale(Mtx34 *mtx, const void *scale);
void Mtx34_dtor(Mtx34 *mtx, s32 mode);
void Model_DrawMtx(void *model, void *layer, Mtx34 *mtx, void *flag);
extern void *g_sceneManager;

/* Draws the NEW mark at its place on layer 18. */
void CNewMark_Draw(CNewMark *self) {
    void *layer = SceneManager_GetLayer(g_sceneManager, 18);
    Mtx34 mtx;
    Vec3f scale;

    Mtx34_ctor(&mtx);
    Mtx34_SetTrans(&mtx, &self->pos);
    scale = self->scale;
    /* this field is an extra scale, not an offset */
    scale.x *= self->offset.x;
    scale.y *= self->offset.y;
    scale.z *= self->offset.z;
    Mtx34_Scale(&mtx, &scale);
    Model_DrawMtx(self->model, layer, &mtx, 0);
    Mtx34_dtor(&mtx, -1);
}
