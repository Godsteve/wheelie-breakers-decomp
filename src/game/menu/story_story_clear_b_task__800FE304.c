/* game/menu/story_story_clear_b_task__800FE304.c: CStoryClearBView_Create. Belongs to game/menu/story_story_clear_b_task.c, kept apart because its declarations differ from its neighbours'. */
/* 800FE304 size 0x208 tested: models from the menu archive: A ED2/A ED4 pictures | live: off when the screen opens: menu runs, view Draw is called, but nothing is on the screen */
#include "wb/menu.h"

#pragma push
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#pragma use_lmw_stmw off
#pragma pool_strings on
/* nw4r::g3d::ResNode: a checked pointer to one node of a model file */
typedef struct ResNodeData {
    /* 0x00 */ s32 size;
    /* 0x04 */ s32 toModel;
    /* 0x08 */ s32 toName;          /* offsets are relative to the node */
    /* 0x0C */ u8 unk0C[0x14];
    /* 0x20 */ Vec3f scale;
    /* 0x2C */ Vec3f rotate;
    /* 0x38 */ Vec3f translate;
    /* 0x44 */ u8 unk44[0x1C];
    /* 0x60 */ s32 toChild;
} ResNodeData;

void Panic__Q24nw4r2dbFPCciPCce(const char *file, int line, const char *format, ...);
extern const char lbl_80267BF0[]; /* "NW4R:Failed assertion !((u32)p & 0x3)" */
extern const char lbl_80267C18[]; /* "g3d_resnode_ac.h" */
extern const char lbl_80267C2C[]; /* "%s::%s: Object not valid." */
extern const char lbl_80267C48[]; /* "g3d_resnode_ac.h" */
extern const char lbl_80268274[]; /* "%s::%s: Object not valid." */
extern const char lbl_80268290[]; /* "g3d_resnode_ac.h" */
extern const char lbl_803B11B0[8]; /* "ResNode" */
extern const char lbl_803B1700[4]; /* "ref" */
extern const char lbl_803B1654[4]; /* "ref" */

/* the wrapper class only holds the pointer; its methods check it on every use */
typedef ResNodeData *ResNode;

static inline ResNodeData *ResNode_ref(ResNode *self) {
    if (*self == NULL) {
        Panic__Q24nw4r2dbFPCciPCce(lbl_80267C48, 0x2C, lbl_80267C2C, lbl_803B11B0, lbl_803B1700);
    }
    return *self;
}

static inline void ResNode_GetTranslate(ResNode *self, Vec3f *out) {
    ResNodeData *data = ResNode_ref(self);

    out->x = data->translate.x;
    out->y = data->translate.y;
    out->z = data->translate.z;
}

typedef struct GraphicsSystem {
    /* 0x00 */ u8 unk0[0x18];
    /* 0x18 */ u8 widescreen;
} GraphicsSystem;

extern GraphicsSystem *g_graphics;
extern void *gLayoutText;
void *operator_new(u32 size, s32 heap);
void *MenuData_GetFile(void *menuData, s32 index);
void *G3dResource_ctor(void *self, void *file);
void *G3dResource_GetResTexByName(void *self, const char *name);
void *Model_ctorResByName(void *self, void *res, const char *name);
void Model_BindTexture(void *model, void **texture);
void Model_ClearOutlineIds(void *model);
s32 Model_FindNode(void *model, const char *name, ResNode *node);
void *Anm_ctorName(void *self, void *res, void *model, s32 kind, const char *name, s32 loop);
void LayoutText_ParseName(void *self, const char *name, s32 *fontSize, s32 *align);
void *CButtonGuide_ctor(void *self, s32 kind, void *menuData);
void CButtonGuide_SetPos(CButtonGuide *self, const Vec3f *pos);
void CButtonGuide_SetWide(CButtonGuide *self, s32 wide);
void *memset(void *dst, s32 value, u32 size);
void *memcpy(void *dst, const void *src, u32 size);
typedef struct PictureView {
    /* 0x00 */ void *models[1];
    /* 0x04 */ void *layoutModels[1];  /* carry the position of each model as a node */
    /* 0x08 */ void *res;
    /* 0x0C */ Vec3f modelPos[1];
    /* 0x18 */ u8 unk18[4];
    /* 0x1C */ s32 modelIndex;
    /* 0x20 */ s32 visible;
    /* 0x24 */ f32 widthScale;  /* 0.75 in widescreen */
} PictureView;

static char sNodeName[1][0x10] = {"Model0"};
static char sModelName[1][0x10] = {"A_ED2"};
static char sTexName[1][0x20] = {"A_ED2"};
static char sWideModelName[1][0x10] = {"A_ED4"};
static char sWideTexName[1][0x20] = {"A_ED4"};

/* Loads the ending picture with Jack after Story Mode from the menu file and takes its place from a layout
 * model. There is one picture for normal and one for wide screens. menuData holds the file. */
void CStoryClearBView_Create(PictureView *self, void *menuData) {
    s32 isWide = 0;
    s32 i;
    void *file;
    void *res;
    void *texture;

    self->widthScale = 1.0f;
    /* on a wide screen everything is made narrower by 3/4, so it is not stretched */
    if (g_graphics->widescreen != 0) {
        isWide = 1;
        self->widthScale = 0.75f;
    }
    self->visible = 0;
    /* open the common menu file */
    file = MenuData_GetFile(menuData, 0);
    res = operator_new(4, 1);
    if (res != NULL) {
        res = G3dResource_ctor(res, file);
    }
    self->res = res;
    for (i = 0; i < 1; i++) {
        void *model;
        ResNode node;

        texture = NULL;

        /* choose picture and texture for the screen shape */
        if (!g_graphics->widescreen) {
            texture = G3dResource_GetResTexByName(self->res, sTexName[i]);
            model = operator_new(0x34, 1);
            if (model != NULL) {
                model = Model_ctorResByName(model, self->res, sModelName[i]);
            }
            self->models[i] = model;
        } else {
            texture = G3dResource_GetResTexByName(self->res, sWideTexName[i]);
            model = operator_new(0x34, 1);
            if (model != NULL) {
                model = Model_ctorResByName(model, self->res, sWideModelName[i]);
            }
            self->models[i] = model;
        }
        /* put the texture on the model */
        Model_BindTexture(self->models[i], &texture);
        Model_ClearOutlineIds(self->models[i]);
        model = operator_new(0x34, 1);
        if (model != NULL) {
            model = Model_ctorResByName(model, self->res, "A8000");
        }
        /* the layout model only gives the position */
        self->layoutModels[i] = model;
        node = NULL;
        if (Model_FindNode(self->layoutModels[i], sNodeName[i], &node)) {
            ResNode_GetTranslate(&node, &self->modelPos[i]);
            if (isWide) {
                /* move towards the middle of the screen (x = 320) */
                self->modelPos[i].x = self->widthScale * (self->modelPos[i].x - 320.0f) + 320.0f;
            }
        }
    }
}
#pragma pop
