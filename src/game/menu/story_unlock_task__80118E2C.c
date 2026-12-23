/* game/menu/story_unlock_task__80118E2C.c: CUnLockView_Create. Belongs to game/menu/story_unlock_task.c, kept apart because its declarations differ from its neighbours'. */
/* 80118E2C size 0x41C proven: m44 and H0000 window */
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
extern const char lbl_803B17C8[4]; /* "ref" */
extern const char lbl_803B17CC[4]; /* "ref" */

/* the wrapper class only holds the pointer; its methods check it on every use */
typedef ResNodeData *ResNode;

static inline ResNodeData *ResNode_ref(ResNode *self) {
    if (*self == NULL) {
        Panic__Q24nw4r2dbFPCciPCce(lbl_80267C48, 0x2C, lbl_80267C2C, lbl_803B11B0, lbl_803B17C8);
    }
    return *self;
}

/* the const version in the original: same text, other copies of the strings */
static inline ResNodeData *ResNode_constRef(const ResNode *self) {
    if (*self == NULL) {
        Panic__Q24nw4r2dbFPCciPCce(lbl_80268290, 0x2C, lbl_80268274, lbl_803B11B0, lbl_803B17CC);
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
typedef struct CUnLockView {
    void *models[2];            /* 0x00 window and button help */
    void *layoutModels[2];      /* 0x08 carry the position of each model as a node */
    void *res;                  /* 0x10 */
    Vec3f modelPos[1];          /* 0x14 */
    Vec3f guidePos;             /* 0x20 the last node */
    u8 unk2C[4];
    s32 visible;                /* 0x30 */
    Vec3f textPos[1];           /* 0x34 */
    Vec3f textSize[1];          /* 0x40 */
    s32 fontSize[1];            /* 0x4C */
    s32 textAlign[1];           /* 0x50 */
    const char *message;        /* 0x54 */
    u8 unk58[4];
    s32 group;                  /* 0x5C */
    s32 messageCount;           /* 0x60 */
    s32 messageIndex;           /* 0x64 */
    CButtonGuide *guide;        /* 0x68 */
    f32 widthScale;             /* 0x6C 0.75 in widescreen */
} CUnLockView;
static char sModelName[2][0x10] = {"m44", "btn1D"};
static char sNodeName[2][0x10] = {"Model0", "Model1"};
void Model_SetZTest(void *model, s32 enable);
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

/* Builds the unlock message window: loads the models from the shared menu data, reads the place of every part
 * and text from a layout model, and makes the button help. */
void CUnLockView_Create(CUnLockView *self, void *menuData) {
    ResNode child;
    s32 isWide = 0;
    s32 i;
    s32 textCount = 0;
    void *file;
    void *res;
    void *texture;
    void *guide;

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
    for (i = 0; i < 2; i++) {
        /* the model that is drawn */
        void *model = operator_new(0x34, 1);
        ResNode node;

        if (model != NULL) {
            model = Model_ctorResByName(model, self->res, sModelName[i]);
        }
        self->models[i] = model;
        Model_BindTexture(self->models[i], &texture);
        Model_SetZTest(self->models[i], 1);
        Model_ClearOutlineIds(self->models[i]);
        model = operator_new(0x34, 1);
        if (model != NULL) {
            model = Model_ctorResByName(model, self->res, "H0000");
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
            /* only the first model carries a text */
            if (i != 1) {
                /* a child of the node marks the place and size of a text */
                ResNode_GetChild(&node, &child);

                if (child != NULL) {
                    const char *name = ResNode_GetName(&child);
                    char text[0x40];

                    memset(text, 0, 0x40);
                    memcpy(text, name, 0x40);
                    if (name != NULL) {
                        ResNode_GetTranslate(&child, &self->textPos[textCount]);
                        ResNode_GetScale(&child, &self->textSize[textCount]);
                        self->textPos[textCount].x = self->widthScale * self->textPos[textCount].x + self->modelPos[i].x;
                        self->textPos[textCount].z = self->modelPos[i].z + self->textPos[textCount].z;
                        /* y is the depth here: brought down to a small range */
                        self->textPos[textCount].y = (self->modelPos[i].y + self->textPos[textCount].y - 20.0f) / 50.0f;
                        /* the name of that child also gives the font size and the alignment */
                        LayoutText_ParseName(gLayoutText, text, &self->fontSize[textCount], &self->textAlign[textCount]);
                        if (isWide) {
                            self->textSize[textCount].x *= self->widthScale;
                        }
                        textCount++;
                    }
                }
            }
        }
    }
    /* button help picture */
    guide = operator_new(0x2C, 1);
    if (guide != NULL) {
        guide = CButtonGuide_ctor(guide, 6, menuData);
    }
    self->guide = (CButtonGuide *)guide;
    CButtonGuide_SetPos(self->guide, &self->guidePos);
    CButtonGuide_SetWide(self->guide, g_graphics->widescreen);
}
#pragma pop
