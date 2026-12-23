/* game/menu/menu_button_guide__80118A84.c: CButtonGuide_Create. Belongs to game/menu/menu_button_guide.c, kept apart because its declarations differ from its neighbours'. */
/* 80118A84 size 0x184 proven: model name from table lbl_802758E0 by type a1 */
#include "wb/menu.h"

typedef struct ButtonGuide {
    void *models[2];
    Vec3f pos;              /* 0x08 */
    u8 visible;
    s32 pad;                /* 0x18 */
    void *res;
    Vec3f scale;            /* 0x20 */
} ButtonGuide;

extern const char *sButtonGuideModelNames[][2];
extern const char *lbl_803B17C0[2]; /* texture names */
extern u8 *g_graphics;
extern u8 *gGameData;
void *operator_new(u32 size, s32 heap);
void *MenuData_GetFile(void *menuData, s32 index);
void *G3dResource_ctor(void *self, void *data);
void *G3dResource_GetResTexByName(void *res, const char *name);
void *Model_ctorResByName(void *self, void *res, const char *name);
void Model_BindTexture(void *model, void **texture);

/* Builds the button help picture. kind chooses the pair of models for one screen: model 0 for the Nunchuk and
 * model 1 for the Classic Controller. */
void CButtonGuide_Create(ButtonGuide *self, u8 kind, void *menuData) {
    void *data = MenuData_GetFile(menuData, 0);
    void *res;
    void *texture;
    s32 i;
    s32 j;

    self->res = NULL;
    res = operator_new(4, 1);
    if (res) {
        res = G3dResource_ctor(res, data);
    }
    self->res = res;
    memset(self->models, 0, sizeof(self->models));
    texture = NULL;
    for (i = 0; i < 2; i++) {
        void *model = operator_new(0x34, 1);
        if (model) {
            model = Model_ctorResByName(model, self->res, sButtonGuideModelNames[kind][i]);
        }
        self->models[i] = model;
        /* both models use the same two textures */
        for (j = 0; j < 2; j++) {
            texture = G3dResource_GetResTexByName(self->res, lbl_803B17C0[j]);
            Model_BindTexture(self->models[i], &texture);
        }
    }
    memset(&self->pos, 0, sizeof(self->pos));
    self->visible = 0;
    /* widescreen: draw it 3/4 as wide */
    if (g_graphics[0x18]) {
        f32 width;
        memset(&self->scale, 0, sizeof(self->scale));
        width = 0.75f;
        self->scale.z = 1.0f;
        self->scale.x = width;
        self->scale.y = 1.0f;
    } else {
        memset(&self->scale, 0, sizeof(self->scale));
        self->scale.x = self->scale.y = self->scale.z = 1.0f;
    }
    /* number of the pad that controls the menus */
    self->pad = *(s32 *)(gGameData + 0x7B38);
}
