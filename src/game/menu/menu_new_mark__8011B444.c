/* game/menu/menu_new_mark__8011B444.c: CNewMark_Create. Belongs to game/menu/menu_new_mark.c, kept apart because its declarations differ from its neighbours'. */
/* 8011B444 size 0x1CC proven: C_new01 model and anims */
#include "wb/menu.h"

extern const char *lbl_803B1800; /* model name */
extern const char *lbl_803B1804; /* texture name */
extern const char *lbl_803B1808; /* animation name */
extern s32 lbl_803B180C;         /* number of animations */
extern u8 *g_graphics;
void *operator_new(u32 size, s32 heap);
void *operator_new_array(u32 size, s32 heap);
void *MenuData_GetFile(void *menuData, s32 index);
void *G3dResource_ctor(void *self, void *data);
void *G3dResource_GetResTexByName(void *res, const char *name);
void *Model_ctorResByName(void *self, void *res, const char *name);
void Model_SetZTest(void *model, s32 enabled);
void Model_BindTexture(void *model, void **texture);
void *Anm_ctorName(void *self, void *res, void *model, s32 kind, const char *name, s32 heap);
void Anm_Stop(void *anm);
void Anm_SetRate(void *anm, f32 rate);

/* Builds the NEW mark that menus put beside new entries: one model from the shared menu data with its
 * animations. */
void CNewMark_Create(CNewMark *self, void *menuData) {
    Vec3f one;
    void *res;
    void *model;
    void *texture;
    s32 i;

    self->model = NULL;
    self->anims = NULL;
    self->res = NULL;
    self->animCount = 0;
    memset(&self->pos, 0, sizeof(self->pos));
    one.x = 1.0f;
    one.y = 1.0f;
    one.z = 1.0f;
    /* an extra scale, 1 in all directions; the field is not an offset */
    memcpy(&self->offset, &one, sizeof(one));
    /* widescreen: draw it 3/4 as wide */
    if (g_graphics[0x18]) {
        f32 width = 0.75f;
        self->scale.z = 1.0f;
        self->scale.x = width;
        self->scale.y = 1.0f;
    } else {
        self->scale.x = self->scale.y = self->scale.z = 1.0f;
    }
    res = operator_new(4, 1);
    if (res) {
        res = G3dResource_ctor(res, MenuData_GetFile(menuData, 0));
    }
    self->res = res;
    model = operator_new(0x34, 1);
    if (model) {
        model = Model_ctorResByName(model, self->res, lbl_803B1800);
    }
    self->model = model;
    Model_SetZTest(model, 1);
    /* the texture is chosen by name */
    texture = G3dResource_GetResTexByName(self->res, lbl_803B1804);
    Model_BindTexture(self->model, &texture);
    /* number of animations */
    if (lbl_803B180C > 0) {
        self->anims = operator_new_array(lbl_803B180C * sizeof(void *), 1);
        self->animCount = lbl_803B180C;
        for (i = 0; i < self->animCount; i++) {
            void *anim = operator_new(0x28, 1);
            if (anim) {
                anim = Anm_ctorName(anim, self->res, self->model, 2, lbl_803B1808, 1);
            }
            self->anims[i] = anim;
            Anm_Stop(self->anims[i]);
            Anm_SetRate(self->anims[i], 1.0f);
        }
    }
}
