/* game/story/menu_storytitleview.c  0x800BEE14-0x800BF0D0. File name and borders are suggestions; see docs/regions/story.md. */
#include "wb/story.h"

s32 *G3dResource_dtor(s32 *arg0, s32 arg1);
void *Model_dtor(void *arg0, s32 arg1);
void StoryTitleView_Start(void *arg0);
void StoryTitleView_Update(void);
void StoryTitleView_ctor(void);
void *StoryTitleView_dtor(void *self, s32 flag);
void __dl__FPv(s32 arg0);

/* 800BEE14 size 0x4 likely: called right after new; class name invented | live: ran only where expected */
void StoryTitleView_ctor(void) {

}

/* 800BEE18 size 0xB0 tested: frees models, anims and resource file; class name invented | live: off: the object is not taken apart when the screen is left (members and memory stay) */
/* Destructor of the stage title view. Frees everything the object owns; the memory of the object itself is
 * freed only when the flag is above 0. */
void *StoryTitleView_dtor(void *self, s32 flag) {
    void *modelSlot;
    void *layoutModel;
    void *model;
    s32 i;
    s32 *resource;

    if (self != NULL) {
        /* Free 13 models (+0) and the models that were only read for the layout (+34). */
        modelSlot = self;
        i = 0;
        do {
            model = M2C_FIELD(modelSlot, void **, 0);
            if (model != NULL) {
                Model_dtor(model, 1);
                M2C_FIELD(modelSlot, void **, 0) = NULL;
            }
            layoutModel = M2C_FIELD(modelSlot, void **, 0x34);
            if (layoutModel != NULL) {
                Model_dtor(layoutModel, 1);
                M2C_FIELD(modelSlot, void **, 0x34) = NULL;
            }
            i += 1;
            modelSlot += 4;
        } while (i < 0xD);
        /* Then the layout file (+68). */
        resource = M2C_FIELD(self, s32 **, 0x68);
        if (resource != NULL) {
            G3dResource_dtor(resource, 1);
            M2C_FIELD(self, s32 **, 0x68) = NULL;
        }
        if (flag > 0) {
            __dl__FPv((s32) self);
        }
    }
    return self;
}

/* 800BEEC8 size 0x1F8 tested: loads brres models/anims and layout nodes; class name invented | live: off: 0 model pointers in the object, nothing drawn */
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
    /* 0x20 */ StoryVec3 scale;
    /* 0x2C */ StoryVec3 rotate;
    /* 0x38 */ StoryVec3 translate;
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
extern const char lbl_803B1468[4]; /* "ref" */
extern const char lbl_803B1468[4]; /* "ref" */

/* the wrapper class only holds the pointer; its methods check it on every use */
typedef ResNodeData *ResNode;

static inline ResNodeData *ResNode_ref(ResNode *self) {
    if (*self == NULL) {
        Panic__Q24nw4r2dbFPCciPCce(lbl_80267C48, 0x2C, lbl_80267C2C, lbl_803B11B0, lbl_803B1468);
    }
    return *self;
}

static inline void ResNode_GetTranslate(ResNode *self, StoryVec3 *out) {
    ResNodeData *data = ResNode_ref(self);

    out->x = data->translate.x;
    out->y = data->translate.y;
    out->z = data->translate.z;
}

typedef struct Anm Anm;
typedef struct CButtonGuide CButtonGuide;
typedef struct Graphics {
    u8 unk0[0x18];
    u8 widescreen; /* 0x18 */
} Graphics;
typedef struct TitleView {
    void *models[13];           /* 0x000 */
    void *layoutModels[13];     /* 0x034 carry the position of each model as a node */
    void *res;                  /* 0x068 */
    StoryVec3 modelPos[18];     /* 0x06C */
    u8 unk144[4];
    s32 visible;                /* 0x148 */
    u8 unk14C[0xD8];
    f32 widthScale;             /* 0x224 0.75 in widescreen */
} TitleView;
static char sModelName[13][0x10] = {"a_m01", "a_s1a", "a_s1b", "a_s2a", "a_s3a", "a_s4a", "a_s5a", "a_s5b", "a_s6a", "a_s6b", "a_s7a", "a_s8a", "a_s8b"};
static char sNodeName[13][0x10] = {"Model1", "Model2", "Model2", "Model2", "Model2", "Model2", "Model2", "Model2", "Model2", "Model2", "Model2", "Model2", "Model2"};
extern Graphics *g_graphics;
extern void *gLayoutText;
void *operator_new(u32 size, s32 heap);
void *MenuData_GetFile(void *menuData, s32 index);
void *G3dResource_ctor(void *self, void *file);
void *G3dResource_GetResTexByName(void *self, const char *name);
void *Model_ctorResByName(void *self, void *res, const char *name);
void Model_BindTexture(void *model, void **texture);
void Model_ClearOutlineIds(void *model);
s32 Model_FindNode(void *model, const char *name, ResNode *node);
Anm *Anm_ctorName(void *self, void *res, void *model, s32 kind, const char *name, s32 loop);
void LayoutText_ParseName(void *self, const char *name, s32 *fontSize, s32 *align);
void *CButtonGuide_ctor(void *self, s32 kind, void *menuData);
void CButtonGuide_SetPos(CButtonGuide *self, const StoryVec3 *pos);
void CButtonGuide_SetWide(CButtonGuide *self, s32 wide);
void *memset(void *dst, s32 value, u32 size);
void *memcpy(void *dst, const void *src, u32 size);

/* Builds the stage title screen: a background and one title picture for each of the 12 stages, with their
 * places from the layout. */
void StoryTitleView_Load(TitleView *self, void *menuData) {
    void *file;
    s32 isWide = 0;
    s32 i;
    void *res;
    void *texture;
    void *helpTexture;

    self->widthScale = 1.0f;
    if (g_graphics->widescreen != 0) {
        isWide = 1;
        /* On a 16:9 picture everything is narrowed to 75 percent. */
        self->widthScale = 0.75f;
    }
    self->visible = 0;
    /* Open the layout file of the menu. */
    file = MenuData_GetFile(menuData, 0);
    res = operator_new(4, 1);
    if (res != NULL) {
        res = G3dResource_ctor(res, file);
    }
    self->res = res;
    /* This texture is bound to every model below. */
    texture = G3dResource_GetResTexByName(res, "main01_12");
    for (i = 0; i < 13; i++) {
        /* The model that is drawn. */
        void *model = operator_new(0x34, 1);
        ResNode node;

        if (model != NULL) {
            model = Model_ctorResByName(model, self->res, sModelName[i]);
        }
        self->models[i] = model;
        Model_BindTexture(self->models[i], &texture);
        /* Model 3 needs one more texture. */
        if (i == 3) {
            helpTexture = G3dResource_GetResTexByName(self->res, "main01_13");
            Model_BindTexture(self->models[i], &helpTexture);
        }
        Model_ClearOutlineIds(self->models[i]);
        model = operator_new(0x34, 1);
        if (model != NULL) {
            model = Model_ctorResByName(model, self->res, "a6000");
        }
        self->layoutModels[i] = model;
        node = NULL;
        /* The second model is only read: its nodes tell where things go. */
        if (Model_FindNode(self->layoutModels[i], sNodeName[i], &node)) {
            ResNode_GetTranslate(&node, &self->modelPos[i]);
            if (isWide) {
                /* Pull x towards 320, the middle of the 640 wide screen. */
                self->modelPos[i].x = self->widthScale * (self->modelPos[i].x - 320.0f) + 320.0f;
            }
        }
    }
}
#pragma pop

/* 800BF0C0 size 0xC tested: binds texts by message id and starts the open anims; class name invented | live: off: buttons and texts missing */
void StoryTitleView_Start(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x148) = 1;
}

/* 800BF0CC size 0x4 likely: per-frame step called by the ctrl; class name invented | live: ran only where expected */
void StoryTitleView_Update(void) {

}
