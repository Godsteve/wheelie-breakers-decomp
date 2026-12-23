#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#pragma use_lmw_stmw off
#pragma pool_strings on
#pragma cplusplus on
extern "C" {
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
    /* 0x64 */ s32 toNext;
} ResNodeData;

void Panic__Q24nw4r2dbFPCciPCce(const char *file, int line, const char *format, ...);
extern const char lbl_80267BF0[]; /* "NW4R:Failed assertion !((u32)p & 0x3)" */
extern const char lbl_80267C18[]; /* "g3d_resnode_ac.h" */
extern const char lbl_80267C2C[]; /* "%s::%s: Object not valid." */
extern const char lbl_80267C48[]; /* "g3d_resnode_ac.h" */
extern const char lbl_80268274[]; /* "%s::%s: Object not valid." */
extern const char lbl_80268290[]; /* "g3d_resnode_ac.h" */
extern const char lbl_803B11B0[8]; /* "ResNode" */
extern const char lbl_803B1350[4]; /* "ref" */
extern const char lbl_803B1354[4]; /* "ref" */

/* the wrapper class only holds the pointer; its methods check it on every use */
typedef ResNodeData *ResNode;

/* Gives the node data and reports an error when there is none. */
static inline ResNodeData *ResNode_ref(ResNode *self) {
    if (*self == NULL) {
        Panic__Q24nw4r2dbFPCciPCce(lbl_80267C48, 0x2C, lbl_80267C2C, lbl_803B11B0, lbl_803B1350);
    }
    return *self;
}

/* the const version in the original: same text, other copies of the strings */
static inline ResNodeData *ResNode_constRef(const ResNode *self) {
    if (*self == NULL) {
        Panic__Q24nw4r2dbFPCciPCce(lbl_80268290, 0x2C, lbl_80268274, lbl_803B11B0, lbl_803B1354);
    }
    return *self;
}

/* Sets the pointer; it must be divisible by 4. */
static inline void ResNode_Init(ResNode *self, void *data) {
    *self = (ResNode)data;
    if (((u32)data & 3) != 0) {
        Panic__Q24nw4r2dbFPCciPCce(lbl_80267C18, 0x2C, lbl_80267BF0);
    }
}

/* First child, next node of the same parent, name and place of a node. An offset of 0 means there is none. */
static inline void ResNode_GetChild(ResNode *self, ResNode *child) {
    ResNodeData *data = ResNode_constRef(self);

    if (data->toChild != 0) {
        ResNode_Init(child, (u8 *)data + data->toChild);
    } else {
        ResNode_Init(child, NULL);
    }
}

static inline void ResNode_GetNext(ResNode *self, ResNode *next) {
    ResNodeData *data = ResNode_constRef(self);

    if (data->toNext != 0) {
        ResNode_Init(next, (u8 *)data + data->toNext);
    } else {
        ResNode_Init(next, NULL);
    }
}

static inline ResNode ResNode_NextOf(const ResNode *self) {
    ResNodeData *data = ResNode_constRef(self);
    ResNode next;

    if (data->toNext != 0) {
        ResNode_Init(&next, (u8 *)data + data->toNext);
    } else {
        ResNode_Init(&next, NULL);
    }
    return next;
}

static inline const char *ResNode_GetName(ResNode *self) {
    ResNodeData *data = ResNode_ref(self);

    if (data->toName != 0) {
        return (const char *)data + data->toName;
    }
    return NULL;
}

static inline void ResNode_GetTranslate(ResNode *self, StoryVec3 *out) {
    ResNodeData *data = ResNode_ref(self);

    out->x = data->translate.x;
    out->y = data->translate.y;
    out->z = data->translate.z;
}

static inline void ResNode_GetScale(ResNode *self, StoryVec3 *out) {
    ResNodeData *data = ResNode_ref(self);

    out->x = data->scale.x;
    out->y = data->scale.y;
    out->z = data->scale.z;
}

typedef struct CButtonGuide CButtonGuide;
typedef struct Graphics {
    u8 unk0[0x18];
    u8 isWide; /* 0x18 */
} Graphics;
typedef struct MenuDialogOk {
    void *models[3]; /* 0x000 */
    void *layoutModels[3]; /* 0x00C: scene model whose nodes hold the places */
    void *anims[6]; /* 0x018 */
    void *res; /* 0x030 */
    StoryVec3 modelPos[3]; /* 0x034 */
    u8 unk58[0x14];
    s32 ready; /* 0x06C */
    StoryVec3 textPos[3]; /* 0x070 */
    StoryVec3 textSize[3]; /* 0x094 */
    s32 fontSize[3]; /* 0x0B8 */
    s32 textAlign[3]; /* 0x0C4 */
    u8 unkD0[0x14];
    CButtonGuide *buttonGuide; /* 0x0E4 */
    f32 wideScale; /* 0x0E8: 0.75 on a wide screen */
} MenuDialogOk;
/* The animations, the models and the nodes that hold their places. m45 is the button,
 * m44 the window with two texts, btn1b the button help. */
static s32 sAnmKind[6] = {2, 0, 2, 0, 2, 0};
static char sAnmName[6][0x40] = {"m32_01", "m32_01", "m32_02", "m32_02", "m32_03", "m32_03"};
static char sModelName[3][0x10] = {"m45", "m44", "btn1b"};
static char sNodeName[3][0x10] = {"Model1", "Model2", "BtnHelp"};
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
void *Anm_ctorName(void *self, void *res, void *model, s32 kind, const char *name, s32 loop);
void LayoutText_ParseName(void *self, const char *name, s32 *fontSize, s32 *align);
void *memset(void *dst, s32 value, u32 size);
void *memcpy(void *dst, const void *src, u32 size);
void Model_SetZTest(void *model, s32 enabled);
void *CButtonGuide_ctor(void *self, s32 kind, void *menuData);
void CButtonGuide_SetPos(CButtonGuide *self, const StoryVec3 *pos);
void CButtonGuide_SetWide(CButtonGuide *self, s32 wide);

/* Loads the models and animations of the dialog with one button. The places of the models and texts come from the
 * nodes of a layout model; on a wide screen they are moved together to 75 percent.
 * Not finished: four pointers that move through the arrays must be in registers r16 to r19 and are in r28 to
 * r31. */
void MenuDialogOk_Load(MenuDialogOk *self, void *menuData) {
    s32 count;
    void *texture;
    void *res;
    struct { s32 isWide; } w; w.isWide = 0;
    void *guide;
    void *file;

    /* The picture is stretched on a wide screen, so everything is made narrower. */
    self->wideScale = 1.0f;
    if (g_graphics->isWide != 0) {
        w.isWide = 1;
        self->wideScale = 0.75f;
    }
    self->ready = 0;
    /* Open the model file of the menu and get its texture. */
    file = MenuData_GetFile(menuData, 0);
    res = operator_new(4, 1);
    if (res != NULL) {
        res = G3dResource_ctor(res, file);
    }
    self->res = res;
    texture = G3dResource_GetResTexByName(res, "main01_06");
    count = 0;
    struct { s32 i; } n;
    for (n.i = 0; n.i < 3; n.i++) {
        void *model = operator_new(0x34, 1);
        ResNode node;

        /* The visible model. */
        if (model != NULL) {
            model = Model_ctorResByName(model, self->res, sModelName[n.i]);
        }
        self->models[n.i] = model;
        Model_BindTexture(self->models[n.i], &texture);
        Model_SetZTest(self->models[n.i], 1);
        Model_ClearOutlineIds(self->models[n.i]);
        /* The layout model "z1200"; the node with the fitting name holds the place. */
        model = operator_new(0x34, 1);
        if (model != NULL) {
            model = Model_ctorResByName(model, self->res, "z1200");
        }
        self->layoutModels[n.i] = model;
        node = NULL;
        if (Model_FindNode(self->layoutModels[n.i], sNodeName[n.i], &node)) {
            ResNode_GetTranslate(&node, &self->modelPos[n.i]);
            /* 320 is the middle of the 640 wide screen. */
            if (w.isWide != 0) {
                self->modelPos[n.i].x = self->wideScale * (self->modelPos[n.i].x - 320.0f) + 320.0f;
            }
            /* The first two nodes have children that hold the places of texts. The third is the button help. */
            if (n.i != 2) {
                ResNode child;

                ResNode_GetChild(&node, &child);
                if (child != NULL) {
                    const char *name = ResNode_GetName(&child);
                    char text[0x40];

                    memset(text, 0, 0x40);
                    memcpy(text, name, 0x40);
                    /* The place of the text counts from the model. Its name holds the font size and the alignment. */
                    if (name != NULL) {
                        ResNode_GetTranslate(&child, &self->textPos[count]);
                        ResNode_GetScale(&child, &self->textSize[count]);
                        self->textPos[count].x = self->wideScale * self->textPos[count].x + self->modelPos[n.i].x;
                        self->textPos[count].z = self->modelPos[n.i].z + self->textPos[count].z;
                        self->textPos[count].y = (self->textPos[count].y + self->modelPos[n.i].y - 20.0f) / 50.0f;
                        LayoutText_ParseName(gLayoutText, text, &self->fontSize[count], &self->textAlign[count]);
                        if (w.isWide != 0) {
                            self->textSize[count].x *= self->wideScale;
                        }
                        count++;
                        /* The second model has a second text in the next node. Its y does not use the y of the node. */
                        if (n.i == 1) {
                            child = ResNode_NextOf(&child);
                            if (child != NULL) {
                                const char *name = ResNode_GetName(&child);
                                char text[0x40];

                                memset(text, 0, 0x40);
                                memcpy(text, name, 0x40);
                                if (name != NULL) {
                                    ResNode_GetTranslate(&child, &self->textPos[count]);
                                    ResNode_GetScale(&child, &self->textSize[count]);
                                    self->textPos[count].x = self->wideScale * self->textPos[count].x + self->modelPos[1].x;
                                    self->textPos[count].z = self->modelPos[1].z + self->textPos[count].z;
                                    self->textPos[count].y = (self->modelPos[1].y - 20.0f) / 50.0f;
                                    LayoutText_ParseName(gLayoutText, text, &self->fontSize[count], &self->textAlign[count]);
                                    if (w.isWide != 0) {
                                        self->textSize[count].x *= self->wideScale;
                                    }
                                    count++;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    /* Six animations, all for the first model. */
    for (s32 i = 0; i < 1; i++) {
        for (s32 j = 0; j < 6; j++) {
            s32 index = j + i * 6;
            void *anm = operator_new(0x28, 1);

            if (anm != NULL) {
                anm = Anm_ctorName(anm, self->res, self->models[i], sAnmKind[j], sAnmName[j], 1);
            }
            self->anims[index] = anm;
        }
    }
    /* The button help, at the place of the third node. */
    guide = operator_new(0x2C, 1);
    if (guide != NULL) {
        guide = CButtonGuide_ctor(guide, 4, menuData);
    }
    self->buttonGuide = (CButtonGuide *)guide;
    CButtonGuide_SetPos(self->buttonGuide, &self->modelPos[2]);
    CButtonGuide_SetWide(self->buttonGuide, g_graphics->isWide);
}
}
#pragma cplusplus reset
