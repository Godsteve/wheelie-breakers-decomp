/* game/menu/story_gp_inter_task__800F15D0.c: CGPInterView_Create. Belongs to game/menu/story_gp_inter_task.c, kept apart because its declarations differ from its neighbours'. */
/* 800F15D0 size 0x664 proven: H_m01 models */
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
extern const char lbl_803B1650[4]; /* "ref" */
extern const char lbl_803B1654[4]; /* "ref" */

/* the wrapper class only holds the pointer; its methods check it on every use */
typedef ResNodeData *ResNode;

static inline ResNodeData *ResNode_ref(ResNode *self) {
    if (*self == NULL) {
        Panic__Q24nw4r2dbFPCciPCce(lbl_80267C48, 0x2C, lbl_80267C2C, lbl_803B11B0, lbl_803B1650);
    }
    return *self;
}

/* the const version in the original: same text, other copies of the strings */
static inline ResNodeData *ResNode_constRef(const ResNode *self) {
    if (*self == NULL) {
        Panic__Q24nw4r2dbFPCciPCce(lbl_80268290, 0x2C, lbl_80268274, lbl_803B11B0, lbl_803B1654);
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
typedef struct GraphicsSystem {
    /* 0x00 */ u8 unk0[0x18];
    /* 0x18 */ u8 widescreen;
} GraphicsSystem;

extern GraphicsSystem *g_graphics;
typedef struct TextRef {
    /* 0x0 */ s32 file;
    /* 0x4 */ s32 group;
    /* 0x8 */ s32 index;
} TextRef; /* size 0xC */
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
typedef struct CGPInterView {
    /* 0x000 */ CTextPaneSet *paneSets;
    /* 0x004 */ void *models[13];        /* the first three are the buttons */
    /* 0x038 */ void *layoutModels[13];  /* carry the position of each model as a node */
    /* 0x06C */ void *anims[6];          /* two per button */
    /* 0x084 */ void *newAnim;
    /* 0x088 */ void *res;
    /* 0x08C */ Vec3f modelPos[12];
    /* 0x11C */ Vec3f guidePos;          /* the last node, "BtnHelp" */
    /* 0x128 */ u8 unk128[8];
    /* 0x130 */ s32 isIdle[3];
    /* 0x13C */ s32 cursor;
    /* 0x140 */ s32 visible;
    /* 0x144 */ Vec3f textPos[6];
    /* 0x18C */ Vec3f textSize[6];
    /* 0x1D4 */ s32 fontSize[6];
    /* 0x1EC */ s32 textAlign[6];
    /* 0x204 */ const char *texts[6];
    /* 0x21C */ CButtonGuide *guide;
    /* 0x220 */ f32 widthScale;          /* 0.75 in widescreen */
    /* 0x224 */ const char *unk224[19];
    /* 0x270 */ const char *unk270[13];
} CGPInterView;

typedef struct InterTextTable {
    TextRef refs[19];
} InterTextTable;

typedef struct InterTextTable2 {
    TextRef refs[13];
} InterTextTable2;

extern const InterTextTable lbl_80259180;
extern const InterTextTable2 lbl_80259264;
extern void *gTextData;
static s32 sAnmKind[2] = {2, 2};
static s32 sNewAnmKind[1] = {2};
static char sAnmName[2][0x40] = {"m32_01", "m32_02"};
static char sNewAnmName[1][0x40] = {"C_new01"};
static const char sTitlePaneName[] = "Model3";
static const char sInfoPaneName[] = "Model5";
typedef struct PaneNodeNames {
    const char *names[2];
} PaneNodeNames;
static const PaneNodeNames sPaneNodeNames = {{sTitlePaneName, sInfoPaneName}};
static char sModelName[13][0x10] = {
    "H_m01", "H_m01", "H_m01", "m51", "e_m14", "C_m40", "C_m41", "C_m42", "C_m43", "C_m44", "C_m45", "C_m46", "C_suv01",
};
static char sNodeName[13][0x10] = {
    "Model0", "Model1", "Model2", "Model3", "Model5", "Model4", "Model4", "Model4", "Model4", "Model4", "Model4", "Model4", "BtnHelp",
};
const char *TextData_GetText(void *self, s32 file, s32 group, s32 index);
void *operator_new_array(u32 size, s32 heap);
void *__construct_new_array(void *array, void *ctor, void *dtor, u32 size, u32 count);
CTextPaneSet *CTextPaneSet_ctor(CTextPaneSet *self);
void *CTextPaneSet_dtor(CTextPaneSet *self, s32 flag);
void CTextPaneSet_CreateFromNode(CTextPaneSet *self, ResNode *node);
CTextPane *CTextPaneSet_GetPane(CTextPaneSet *self, s32 index);

static inline void NarrowPane(CGPInterView *self, CTextPane *pane) {
    pane->pos.x = (pane->pos.x - 320.0f) * self->widthScale + 320.0f;
    pane->scale.x *= self->widthScale;
}
/* Loads everything the Intermission view shows: 13 pictures from the menu file, their places from the layout
 * model "H5200", the menu line animations, the text panes, the texts and the button help. menuData is the
 * common menu data that holds the file. */
void CGPInterView_Create(CGPInterView *self, void *menuData) {
    ResNode child;
    s32 isWide = 0;
    s32 i, j;
    void *file;
    void *res;
    void *anm;
    void *guide;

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
    /* one picture and one layout model per entry */
    for (i = 0; i < 13; i++) {
        void *model = operator_new(0x34, 1);
        ResNode node;

        if (model != NULL) {
            model = Model_ctorResByName(model, self->res, sModelName[i]);
        }
        self->models[i] = model;
        Model_ClearOutlineIds(self->models[i]);
        model = operator_new(0x34, 1);
        if (model != NULL) {
            model = Model_ctorResByName(model, self->res, "H5200");
        }
        self->layoutModels[i] = model;
        /* take the place of the picture from a node of the layout model */
        node = NULL;
        if (Model_FindNode(self->layoutModels[i], sNodeName[i], &node)) {
            ResNode_GetTranslate(&node, &self->modelPos[i]);
            if (isWide) {
                /* move towards the middle of the screen (x = 320) */
                self->modelPos[i].x = self->widthScale * (self->modelPos[i].x - 320.0f) + 320.0f;
            }
            /* the three menu lines also have a child node for their text */
            if (i < 3) {
                ResNode_GetChild(&node, &child);

                if (child != NULL) {
                    const char *name = ResNode_GetName(&child);
                    char text[0x40];

                    memset(text, 0, 0x40);
                    memcpy(text, name, 0x40);
                    if (name != NULL) {
                        ResNode_GetTranslate(&child, &self->textPos[i]);
                        ResNode_GetScale(&child, &self->textSize[i]);
                        self->textPos[i].x = self->widthScale * self->textPos[i].x + self->modelPos[i].x;
                        self->textPos[i].z = self->modelPos[i].z + self->textPos[i].z;
                        /* the name of the node holds the font size and the alignment */
                        LayoutText_ParseName(gLayoutText, text, &self->fontSize[i], &self->textAlign[i]);
                        if (isWide) {
                            self->textSize[i].x *= self->widthScale;
                        }
                    }
                }
            }
        }
    }
    for (i = 0; i < 3; i++) {
        /* two animations per menu line: 0 when the cursor comes, 1 when it leaves */
        for (j = 0; j < 2; j++) {
            s32 index = j + i * 2;

            anm = operator_new(0x28, 1);
            if (anm != NULL) {
                anm = Anm_ctorName(anm, self->res, self->models[i], sAnmKind[j], sAnmName[j], 1);
            }
            self->anims[index] = anm;
        }
    }
    anm = operator_new(0x28, 1);
    if (anm != NULL) {
        /* animation of the NEW mark */
        anm = Anm_ctorName(anm, self->res, self->models[12], sNewAnmKind[0], sNewAnmName[0], 1);
    }
    self->newAnim = anm;
    /* two sets of text panes; the extra 0x10 bytes hold the header of the array */
    self->paneSets = __construct_new_array(operator_new_array(2 * sizeof(CTextPaneSet) + 0x10, 1), CTextPaneSet_ctor, CTextPaneSet_dtor, sizeof(CTextPaneSet), 2);
    memset(self->paneSets, 0, 2 * sizeof(CTextPaneSet));
    {
        /* fill the pane sets from their nodes in the layout */
        PaneNodeNames nodeNames = sPaneNodeNames;
        ResNode node = NULL;

        for (i = 0; i < 2; i++) {
            char name[0x20];

            memset(name, 0, 0x20);
            memcpy(name, nodeNames.names[i], 0x20);
            if (Model_FindNode(self->layoutModels[i], name, &node)) {
                CTextPaneSet_CreateFromNode(&self->paneSets[i], &node);
                if (isWide) {
                    s32 count = self->paneSets[i].count;
                    s32 k;

                    for (k = 0; k < count; k++) {
                        NarrowPane(self, CTextPaneSet_GetPane(&self->paneSets[i], k));
                    }
                }
            }
        }
    }
    {
        /* look up the 19 texts of the title box (one per race and the rank line) */
        InterTextTable table = lbl_80259180;
        void *textData;

        textData = gTextData;
        if (textData != NULL) {
            for (i = 0; i < 19; i++) {
                self->unk224[i] = TextData_GetText(gTextData, table.refs[i].file, table.refs[i].group, table.refs[i].index);
            }
        }
        {
            /* look up the 13 course texts */
            InterTextTable2 table2 = lbl_80259264;

            if (textData != NULL) {
                for (i = 0; i < 13; i++) {
                    self->unk270[i] = TextData_GetText(gTextData, table2.refs[i].file, table2.refs[i].group, table2.refs[i].index);
                }
            }
        }
    }
    /* button help */
    guide = operator_new(0x2C, 1);
    if (guide != NULL) {
        guide = CButtonGuide_ctor(guide, 9, menuData);
    }
    self->guide = (CButtonGuide *)guide;
    CButtonGuide_SetPos(self->guide, &self->guidePos);
    CButtonGuide_SetWide(self->guide, g_graphics->widescreen);
}
#pragma pop
