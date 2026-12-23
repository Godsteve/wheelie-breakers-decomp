/* game/story/menu_storyview__800B80E8.c: StoryView_Load. Belongs to game/story/menu_storyview.c, kept apart because its declarations differ from its neighbours'. */
/* 800B80E8 size 0x740 tested: loads brres models/anims and layout nodes; class name invented | live: off: 0 model pointers in the object, nothing drawn */
#include "wb/story.h"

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
extern const char lbl_803B13E8[4]; /* "ref" */
extern const char lbl_803B13EC[4]; /* "ref" */

/* the wrapper class only holds the pointer; its methods check it on every use */
typedef ResNodeData *ResNode;

static inline ResNodeData *ResNode_ref(ResNode *self) {
    if (*self == NULL) {
        Panic__Q24nw4r2dbFPCciPCce(lbl_80267C48, 0x2C, lbl_80267C2C, lbl_803B11B0, lbl_803B13E8);
    }
    return *self;
}

/* the const version in the original: same text, other copies of the strings */
static inline ResNodeData *ResNode_constRef(const ResNode *self) {
    if (*self == NULL) {
        Panic__Q24nw4r2dbFPCciPCce(lbl_80268290, 0x2C, lbl_80268274, lbl_803B11B0, lbl_803B13EC);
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

typedef struct Anm Anm;
typedef struct CButtonGuide CButtonGuide;
typedef struct Graphics {
    u8 unk0[0x18];
    u8 widescreen; /* 0x18 */
} Graphics;
typedef struct TextPaneSet TextPaneSet;
typedef struct StoryMenuView {
    TextPaneSet *textPanes;     /* 0x000 text places of model 0 */
    void *models[3];            /* 0x004 the first two are the buttons */
    void *layoutModels[3];      /* 0x010 carry the position of each model as a node */
    Anm *anims[12];             /* 0x01C six per button */
    void *guideModels[1];       /* 0x04C */
    void *guideLayouts[1];      /* 0x050 */
    void *charModel;            /* 0x054 picture of the character */
    void *charLayout;           /* 0x058 */
    void *res;                  /* 0x05C */
    StoryVec3 modelPos[3];      /* 0x060 */
    StoryVec3 guidePos[1];      /* 0x084 */
    StoryVec3 charPos;          /* 0x090 */
    u8 unk9C[0x18];
    s32 cursor;                 /* 0x0B4 */
    s32 visible;                /* 0x0B8 */
    StoryVec3 textPos[28];      /* 0x0BC */
    StoryVec3 textSize[28];     /* 0x20C */
    s32 fontSize[28];           /* 0x35C */
    s32 textAlign[28];          /* 0x3CC */
    const char *texts[28];      /* 0x43C */
    u8 unk4AC[0x20];
    CButtonGuide *guide;        /* 0x4CC */
    f32 widthScale;             /* 0x4D0 0.75 in widescreen */
} StoryMenuView;
static s32 sAnmKind[6] = {2, 0, 2, 0, 2, 0};
static char sAnmName[6][0x40] = {"m32_01", "m32_01", "m32_02", "m32_02", "m32_03", "m32_03"};
static char sModelName[3][0x10] = {"m46", "m46", "m47"};
static char sNodeName[3][0x10] = {"Model6", "Model7", "Model8"};
static char sGuideNode[1][0x10] = {"BtnHelp"};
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

/* one text place of a layout node */
typedef struct TextPane {
    /* 0x00 */ StoryVec3 pos;
    /* 0x0C */ f32 width;
} TextPane;
typedef struct TextPaneSet {
    /* 0x00 */ StoryVec3 pos;
    /* 0x0C */ void *panes;
    /* 0x10 */ s32 count;
} TextPaneSet;
void *operator_new_array(u32 size, s32 heap);
void *__construct_new_array(void *block, void *ctor, void *dtor, u32 size, u32 count);
TextPaneSet *CTextPaneSet_ctor(TextPaneSet *self);
TextPaneSet *CTextPaneSet_dtor(TextPaneSet *self, s32 flag);
void CTextPaneSet_CreateFromNode(TextPaneSet *self, ResNode *node);
TextPane *CTextPaneSet_GetPane(TextPaneSet *self, u32 index);
typedef struct PaneNodeNames {
    const char *names[1];
} PaneNodeNames;
extern const PaneNodeNames lbl_803B3A70; /* "Model8" */
void *Model_ctorFile(void *self, const void *file, s32 index);
void *CStoryCharFile_GetCharData(void *self);
void *CStoryCharFile_GetPosData(void *self);

/* Builds the story menu: buttons and window from the menu layout file, the picture of the character from its
 * own file, the text places of the window and the button guide. charFile holds the loaded character files. */
void StoryView_Load(StoryMenuView *self, void *menuData, void *charFile) {
    ResNode child;
    s32 isWide = 0;
    s32 i, j;
    void *file;
    void *res;
    void *texture;
    void *guide;
    void *model;
    StoryVec3 zero;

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
    texture = G3dResource_GetResTexByName(res, "main01_06");
    for (i = 0; i < 3; i++) {
        /* The model that is drawn. */
        void *model = operator_new(0x34, 1);
        ResNode node;

        if (model != NULL) {
            model = Model_ctorResByName(model, self->res, sModelName[i]);
        }
        self->models[i] = model;
        Model_BindTexture(self->models[i], &texture);
        Model_ClearOutlineIds(self->models[i]);
        model = operator_new(0x34, 1);
        if (model != NULL) {
            model = Model_ctorResByName(model, self->res, "a0000");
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
            /* The child node describes the text: place, size (its scale) and, in its name, font size and alignment. */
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
            /* Six animations per button: two each for selected, idle and pressed. */
            s32 index = j + i * 6;
            void *anm = operator_new(0x28, 1);

            if (anm != NULL) {
                anm = Anm_ctorName(anm, self->res, self->models[i], sAnmKind[j], sAnmName[j], 1);
            }
            self->anims[index] = (Anm *)anm;
        }
    }
    {
        /* The button help. */
        void *helpTexture = G3dResource_GetResTexByName(self->res, "main01_08");

        for (i = 0; i < 1; i++) {
            void *model = operator_new(0x34, 1);
            ResNode node;

            if (model != NULL) {
                model = Model_ctorResByName(model, self->res, "Btn3A");
            }
            self->guideModels[i] = model;
            Model_BindTexture(self->guideModels[i], &texture);
            Model_BindTexture(self->guideModels[i], &helpTexture);
            Model_ClearOutlineIds(self->guideModels[i]);
            model = operator_new(0x34, 1);
            if (model != NULL) {
                model = Model_ctorResByName(model, self->res, "a0000");
            }
            self->guideLayouts[i] = model;
            node = NULL;
            if (Model_FindNode(self->guideLayouts[i], sGuideNode[i], &node)) {
                ResNode_GetTranslate(&node, &self->guidePos[i]);
                if (isWide) {
                    self->guidePos[i].x = self->widthScale * (self->guidePos[i].x - 320.0f) + 320.0f;
                }
            }
        }
    }
    /* The character picture; its place comes from a second file with a node for it. */
    zero.x = 0.0f;
    zero.y = 0.0f;
    zero.z = 0.0f;
    self->charPos.x = zero.x;
    self->charPos.y = zero.y;
    self->charPos.z = zero.z;
    file = CStoryCharFile_GetCharData(charFile);
    model = operator_new(0x34, 0);
    if (model != NULL) {
        model = Model_ctorFile(model, file, 0);
    }
    self->charModel = model;
    Model_ClearOutlineIds(self->charModel);
    file = CStoryCharFile_GetPosData(charFile);
    model = operator_new(0x34, 1);
    if (model != NULL) {
        model = Model_ctorFile(model, file, 0);
    }
    self->charLayout = model;
    {
        ResNode node = NULL;

        /* Node Model9 is where the character stands. */
        if (Model_FindNode(self->charLayout, "Model9", &node)) {
            ResNode_GetTranslate(&node, &self->charPos);
            if (isWide) {
                self->charPos.x = (self->charPos.x - 320.0f) * self->widthScale + 320.0f;
            }
        }
    }
    /* One set of text places, made from the nodes under one layout node. */
    self->textPanes = __construct_new_array(operator_new_array(1 * sizeof(TextPaneSet) + 0x10, 1), CTextPaneSet_ctor, CTextPaneSet_dtor, sizeof(TextPaneSet), 1);
    memset(self->textPanes, 0, 1 * sizeof(TextPaneSet));
    {
        PaneNodeNames nodeNames = lbl_803B3A70;
        ResNode node = NULL;

        for (i = 0; i < 1; i++) {
            char name[0x20];

            memset(name, 0, 0x20);
            memcpy(name, nodeNames.names[i], 0x20);
            if (Model_FindNode(self->layoutModels[i], name, &node)) {
                CTextPaneSet_CreateFromNode(&self->textPanes[i], &node);
                if (isWide) {
                    s32 count = self->textPanes[i].count;
                    s32 k;

                    for (k = 0; k < count; k++) {
                        /* Text places are narrowed one by one for 16:9. */
                        TextPane *pane = CTextPaneSet_GetPane(&self->textPanes[i], k);

                        pane->pos.x = (pane->pos.x - 320.0f) * self->widthScale + 320.0f;
                        pane->width = pane->width * self->widthScale;
                    }
                }
            }
        }
    }
    /* The button guide. */
    guide = operator_new(0x2C, 1);
    if (guide != NULL) {
        guide = CButtonGuide_ctor(guide, 0, menuData);
    }
    self->guide = (CButtonGuide *)guide;
    CButtonGuide_SetPos(self->guide, &self->guidePos[0]);
    CButtonGuide_SetWide(self->guide, g_graphics->widescreen);
}
