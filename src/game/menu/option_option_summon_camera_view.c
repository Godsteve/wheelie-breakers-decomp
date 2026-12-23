/* game/menu/option_option_summon_camera_view.c  0x80123000-0x80123518. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

void *Anm_dtor(void *arg0, s32 arg1);
s32 *G3dResource_dtor(s32 *arg0, s32 arg1);
void *Model_dtor(void *arg0, s32 arg1);
void OptionSummonCameraView_ctor(void);
void *OptionSummonCameraView_dtor(void *self, s32 mode);
void __dl__FPv(s32 arg0);

/* 80123000 size 0x4 proven: empty */
void OptionSummonCameraView_ctor(void) {

}

/* 80123004 size 0xE4 proven: frees models, anims */
/* Frees the "Summoning Camera" option page. The view itself is freed only when mode is above 0. Returns the
 * view. */
void *OptionSummonCameraView_dtor(void *self, s32 mode) {
    void *animEntry;
    void *modelEntry;
    void *anim;
    void *layoutModel;
    void *model;
    s32 animIndex;
    s32 modelIndex;
    s32 *res;

    if (self != NULL) {
        /* 5 models at +0 and 5 layout models at +0x14 */
        modelEntry = self;
        modelIndex = 0;
        do {
            model = M2C_FIELD(modelEntry, void **, 0);
            if (model != NULL) {
                Model_dtor(model, 1);
                M2C_FIELD(modelEntry, void **, 0) = NULL;
            }
            layoutModel = M2C_FIELD(modelEntry, void **, 0x14);
            if (layoutModel != NULL) {
                Model_dtor(layoutModel, 1);
                M2C_FIELD(modelEntry, void **, 0x14) = NULL;
            }
            modelIndex += 1;
            modelEntry += 4;
        } while (modelIndex < 5);
        /* 12 animations at +0x64 */
        animEntry = self;
        animIndex = 0;
        do {
            anim = M2C_FIELD(animEntry, void **, 0x64);
            if (anim != NULL) {
                Anm_dtor(anim, 1);
                M2C_FIELD(animEntry, void **, 0x64) = NULL;
            }
            animIndex += 1;
            animEntry += 4;
        } while (animIndex < 0xC);
        /* model file at +0x94 */
        res = M2C_FIELD(self, s32 **, 0x94);
        if (res != NULL) {
            G3dResource_dtor(res, 1);
            M2C_FIELD(self, s32 **, 0x94) = NULL;
        }
        if (mode > 0) {
            __dl__FPv((s32) self);
        }
    }
    return self;
}

/* 801230E8 size 0x430 proven: window with two choices */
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
extern const char lbl_803B1880[4]; /* "ref" */
extern const char lbl_803B1884[4]; /* "ref" */

/* the wrapper class only holds the pointer; its methods check it on every use */
typedef ResNodeData *ResNode;

static inline ResNodeData *ResNode_ref(ResNode *self) {
    if (*self == NULL) {
        Panic__Q24nw4r2dbFPCciPCce(lbl_80267C48, 0x2C, lbl_80267C2C, lbl_803B11B0, lbl_803B1880);
    }
    return *self;
}

/* the const version in the original: same text, other copies of the strings */
static inline ResNodeData *ResNode_constRef(const ResNode *self) {
    if (*self == NULL) {
        Panic__Q24nw4r2dbFPCciPCce(lbl_80268290, 0x2C, lbl_80268274, lbl_803B11B0, lbl_803B1884);
    }
    return *self;
}

static inline void ResNode_Init(ResNode *self, void *data) {
    *self = (ResNode)data;
    if (((u32)data & 3) != 0) {
        Panic__Q24nw4r2dbFPCciPCce(lbl_80267C18, 0x2C, lbl_80267BF0);
    }
}

static inline void ResNode_GetChild(ResNode *self, ResNode *child) {
    ResNodeData *data = ResNode_constRef(self);

    if (data->toChild != 0) {
        ResNode_Init(child, (u8 *)data + data->toChild);
    } else {
        ResNode_Init(child, NULL);
    }
}

static inline const char *ResNode_GetName(ResNode *self) {
    ResNodeData *data = ResNode_ref(self);

    if (data->toName != 0) {
        return (const char *)data + data->toName;
    }
    return NULL;
}

static inline void ResNode_GetTranslate(ResNode *self, Vec3f *out) {
    ResNodeData *data = ResNode_ref(self);

    out->x = data->translate.x;
    out->y = data->translate.y;
    out->z = data->translate.z;
}

static inline void ResNode_GetScale(ResNode *self, Vec3f *out) {
    ResNodeData *data = ResNode_ref(self);

    out->x = data->scale.x;
    out->y = data->scale.y;
    out->z = data->scale.z;
}

typedef struct Anm Anm;
typedef struct Graphics {
    u8 unk0[0x18];
    u8 widescreen; /* 0x18 */
} Graphics;
typedef struct OptionSummonCameraView {
    void *models[5];            /* 0x00 the first two are the buttons */
    void *layoutModels[5];      /* 0x14 carry the position of each model as a node */
    Vec3f modelPos[5];          /* 0x28 */
    Anm *anims[12];             /* 0x64 six per button */
    void *res;                  /* 0x94 */
    u8 unk98[8];
    s32 itemState[2];           /* 0xA0 */
    s32 cursor;                 /* 0xA8 */
    s32 visible;                /* 0xAC */
    Vec3f textPos[5];           /* 0xB0 */
    Vec3f textSize[5];          /* 0xEC */
    s32 fontSize[5];            /* 0x128 */
    s32 textAlign[5];           /* 0x13C */
    const char *texts[5];       /* 0x150 */
    u8 canClose;                /* 0x164 */
    f32 widthScale;             /* 0x168 0.75 in widescreen */
} OptionSummonCameraView;
static s32 sAnmKind[6] = {2, 0, 2, 0, 2, 0};
static char sAnmName[6][0x40] = {"m32_01", "m32_01", "m32_02", "m32_02", "m32_05", "m32_03"};
static char sModelName[5][0x10] = {"F_m01", "F_m01", "F_m05", "Btn3A", "C_btn3A"};
static char sNodeName[5][0x10] = {"Model10", "Model11", "Model9", "BtnHelp", "BtnHelp"};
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
void CButtonGuide_SetPos(CButtonGuide *self, const Vec3f *pos);
void CButtonGuide_SetWide(CButtonGuide *self, s32 wide);
void *memset(void *dst, s32 value, u32 size);
void *memcpy(void *dst, const void *src, u32 size);

/* Builds the "Summoning Camera" option page: loads the models from the shared menu data, reads the place of
 * every part and text from a layout model, and makes the animations of the two items. */
void OptionSummonCameraView_Create(OptionSummonCameraView *self, void *menuData) {
    ResNode child;
    s32 isWide = 0;
    s32 i, j;
    void *file;
    void *res;
    void *texture;
    void *helpTexture;

    /* in widescreen everything is made 3/4 as wide */
    self->widthScale = 1.0f;
    if (g_graphics->widescreen != 0) {
        isWide = 1;
        self->widthScale = 0.75f;
    }
    self->visible = 0;
    /* all models are in file 0 of the shared menu data */
    file = MenuData_GetFile(menuData, 0);
    res = operator_new(4, 1);
    if (res != NULL) {
        res = G3dResource_ctor(res, file);
    }
    self->res = res;
    texture = G3dResource_GetResTexByName(res, "main01_06");
    for (i = 0; i < 5; i++) {
        /* the model that is drawn */
        void *model = operator_new(0x34, 1);
        ResNode node;

        if (model != NULL) {
            model = Model_ctorResByName(model, self->res, sModelName[i]);
        }
        self->models[i] = model;
        /* the models 3 and 4 are the button help and also use the texture main01_08 */
        if (i >= 3) {
            helpTexture = G3dResource_GetResTexByName(self->res, "main01_08");
            Model_BindTexture(self->models[i], &helpTexture);
        }
        Model_BindTexture(self->models[i], &texture);
        Model_ClearOutlineIds(self->models[i]);
        model = operator_new(0x34, 1);
        if (model != NULL) {
            model = Model_ctorResByName(model, self->res, "F3000");
        }
        self->layoutModels[i] = model;
        /* the layout model is not drawn; its nodes give the places */
        node = NULL;
        if (Model_FindNode(self->layoutModels[i], sNodeName[i], &node)) {
            ResNode_GetTranslate(&node, &self->modelPos[i]);
            if (isWide) {
                /* squeeze the place towards the screen centre, x = 320 */
                self->modelPos[i].x = self->widthScale * (self->modelPos[i].x - 320.0f) + 320.0f;
            }
            /* a child of the node marks the place and size of a text */
            ResNode_GetChild(&node, &child);

            if (child != NULL && i < 3) {
                const char *name = ResNode_GetName(&child);
                char text[0x40];

                memset(text, 0, 0x40);
                memcpy(text, name, 0x40);
                if (name != NULL) {
                    ResNode_GetTranslate(&child, &self->textPos[i]);
                    ResNode_GetScale(&child, &self->textSize[i]);
                    self->textPos[i].x = self->widthScale * self->textPos[i].x + self->modelPos[i].x;
                    self->textPos[i].z = self->modelPos[i].z + self->textPos[i].z;
                    /* the name of that child also gives the font size and the alignment */
                    LayoutText_ParseName(gLayoutText, text, &self->fontSize[i], &self->textAlign[i]);
                    if (isWide) {
                        self->textSize[i].x *= self->widthScale;
                    }
                }
            }
        }
    }
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 6; j++) {
            /* six animations for each of the two items */
            s32 index = j + i * 6;
            void *anm = operator_new(0x28, 1);

            if (anm != NULL) {
                anm = Anm_ctorName(anm, self->res, self->models[i], sAnmKind[j], sAnmName[j], 1);
            }
            self->anims[index] = (Anm *)anm;
        }
    }
}
#pragma pop
