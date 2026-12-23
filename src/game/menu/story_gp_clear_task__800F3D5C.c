/* game/menu/story_gp_clear_task__800F3D5C.c: CGPClearView_Create. Belongs to game/menu/story_gp_clear_task.c, kept apart because its declarations differ from its neighbours'. */
/* 800F3D5C size 0x208 tested: models from the menu archive: B GP1 picture and cup model | live: off when the screen opens: menu runs, view Draw is called, but nothing is on the screen */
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
extern const char lbl_803B1698[4]; /* "ref" */
extern const char lbl_803B1654[4]; /* "ref" */

/* the wrapper class only holds the pointer; its methods check it on every use */
typedef ResNodeData *ResNode;

static inline ResNodeData *ResNode_ref(ResNode *self) {
    if (*self == NULL) {
        Panic__Q24nw4r2dbFPCciPCce(lbl_80267C48, 0x2C, lbl_80267C2C, lbl_803B11B0, lbl_803B1698);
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
typedef struct CGPClearView {
    /* 0x00 */ void *models[5];        /* background and the four parts of the cup */
    /* 0x14 */ void *layoutModels[5];  /* carry the position of each model as a node */
    /* 0x28 */ void *res;
    /* 0x2C */ void *anims[4];
    /* 0x3C */ Vec3f modelPos[5];
    /* 0x78 */ u8 unk78[4];
    /* 0x7C */ s32 visible;
    /* 0x80 */ f32 widthScale;         /* 0.75 in widescreen */
} CGPClearView;

extern s32 lbl_803B2018[1]; /* animation kind, 0 */
static char sAnmName[1][0x40] = {"o70_CUP"};
static char sModelName[5][0x10] = {"B_GP1", "o70_CUP1", "o70_CUP2", "o70_CUP3", "o70_CUP4"};
static char sNodeName[5][0x10] = {"Model0", "Model1", "Model1", "Model1", "Model1"};

/* Loads the pictures for a won cup from the menu file: picture 0 for all cups and one for each of the four
 * cups, with their animations. The places come from the layout model "B7100". menuData holds the file. */
void CGPClearView_Create(CGPClearView *self, void *menuData) {
    void *file;
    s32 isWide = 0;
    s32 i, j;
    void *res;

    self->visible = 0;
    self->widthScale = 1.0f;
    /* on a wide screen everything is made narrower by 3/4, so it is not stretched */
    if (g_graphics->widescreen != 0) {
        isWide = 1;
        self->widthScale = 0.75f;
    }
    /* open the common menu file */
    file = MenuData_GetFile(menuData, 0);
    res = operator_new(4, 1);
    if (res != NULL) {
        res = G3dResource_ctor(res, file);
    }
    self->res = res;
    /* five pictures */
    for (i = 0; i < 5; i++) {
        void *model = operator_new(0x34, 1);
        ResNode node;

        if (model != NULL) {
            model = Model_ctorResByName(model, self->res, sModelName[i]);
        }
        self->models[i] = model;
        Model_ClearOutlineIds(self->models[i]);
        model = operator_new(0x34, 1);
        if (model != NULL) {
            /* the layout model only gives the position */
            model = Model_ctorResByName(model, self->res, "B7100");
        }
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
    {
    s32 i, j;

    /* one animation for each cup picture (models 1 to 4) */
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 1; j++) {
            s32 index = j + i;
            void *anm = operator_new(0x28, 1);

            if (anm != NULL) {
                anm = Anm_ctorName(anm, self->res, self->models[i + 1], lbl_803B2018[j], sAnmName[j], 1);
            }
            self->anims[index] = anm;
        }
    }
    }
}
#pragma pop
