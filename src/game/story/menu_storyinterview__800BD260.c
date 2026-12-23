/* game/story/menu_storyinterview__800BD260.c: StoryInterView_Load. Belongs to game/story/menu_storyinterview.c, kept apart because its declarations differ from its neighbours'. */
/* 800BD260 size 0x62C tested: loads brres models/anims and layout nodes; class name invented | live: off: 0 model pointers in the object, nothing drawn */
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
extern const char lbl_803B1438[4]; /* "ref" */
extern const char lbl_803B143C[4]; /* "ref" */

/* the wrapper class only holds the pointer; its methods check it on every use */
typedef ResNodeData *ResNode;

static inline ResNodeData *ResNode_ref(ResNode *self) {
    if (*self == NULL) {
        Panic__Q24nw4r2dbFPCciPCce(lbl_80267C48, 0x2C, lbl_80267C2C, lbl_803B11B0, lbl_803B1438);
    }
    return *self;
}

/* the const version in the original: same text, other copies of the strings */
static inline ResNodeData *ResNode_constRef(const ResNode *self) {
    if (*self == NULL) {
        Panic__Q24nw4r2dbFPCciPCce(lbl_80268290, 0x2C, lbl_80268274, lbl_803B11B0, lbl_803B143C);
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
typedef struct StoryInterMenuView {
    TextPaneSet *textPanes;     /* 0x000 text places of models 0 and 1 */
    void *models[13];           /* 0x004 the first three are the buttons */
    void *layoutModels[13];     /* 0x038 carry the position of each model as a node */
    Anm *anims[6];              /* 0x06C two per button */
    void *res;                  /* 0x084 */
    StoryVec3 modelPos[12];     /* 0x088 */
    StoryVec3 guidePos;         /* 0x118 the last node */
    u8 unk124[8];
    s32 buttonState[3];         /* 0x12C */
    s32 cursor;                 /* 0x138 */
    s32 visible;                /* 0x13C */
    StoryVec3 textPos[6];       /* 0x140 */
    StoryVec3 textSize[6];      /* 0x188 */
    s32 fontSize[6];            /* 0x1D0 */
    s32 textAlign[6];           /* 0x1E8 */
    const char *texts[6];       /* 0x200 */
    CButtonGuide *guide;        /* 0x218 */
    f32 widthScale;             /* 0x21C 0.75 in widescreen */
    const char *titles[24];     /* 0x220 titles, then two sets of subtitles */
    const char *placeNames[13]; /* 0x280 */
} StoryInterMenuView;
static s32 sAnmKind[2] = {2, 2};
static char sAnmName[2][0x40] = {"m32_01", "m32_02"};
static char sModelName[13][0x10] = {"H_m01", "H_m01", "H_m01", "m51", "e_m14", "C_m40", "C_m41", "C_m42", "C_m43", "C_m44", "C_m45", "C_m46", "btn2A"};
static char sNodeName[13][0x10] = {"Model0", "Model1", "Model2", "Model3", "Model5", "Model4", "Model4", "Model4", "Model4", "Model4", "Model4", "Model4", "BtnHelp"};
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
    const char *names[2];
} PaneNodeNames;
extern const PaneNodeNames lbl_803B3B18; /* "Model3", "Model5" */
typedef struct TextId {
    s32 file;
    s32 group;
    s32 id;
} TextId;
extern void *gTextData;
const char *TextData_GetText(void *self, s32 file, s32 group, s32 id);

/* Builds the intermission menu: 13 models, of which the first three are the buttons, two sets of text places,
 * the titles of all chapters and the names of the courses, and the button guide. */
void StoryInterView_Load(StoryInterMenuView *self, void *menuData) {
    ResNode child;
    s32 isWide = 0;
    s32 i, j;
    void *file;
    void *res;
    void *guide;
    void *textData;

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
    for (i = 0; i < 13; i++) {
        /* The model that is drawn. */
        void *model = operator_new(0x34, 1);
        ResNode node;

        if (model != NULL) {
            model = Model_ctorResByName(model, self->res, sModelName[i]);
        }
        self->models[i] = model;
        Model_ClearOutlineIds(self->models[i]);
        model = operator_new(0x34, 1);
        if (model != NULL) {
            model = Model_ctorResByName(model, self->res, "H5100");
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
            /* Only the three buttons have a text of their own. */
            if (i < 3) {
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
    }
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 2; j++) {
            /* Two animations per button: selected and idle. */
            s32 index = j + i * 2;
            void *anm = operator_new(0x28, 1);

            if (anm != NULL) {
                anm = Anm_ctorName(anm, self->res, self->models[i], sAnmKind[j], sAnmName[j], 1);
            }
            self->anims[index] = (Anm *)anm;
        }
    }
    /* Two sets of text places: one for the chapter title, one for the name of the place. */
    self->textPanes = __construct_new_array(operator_new_array(2 * sizeof(TextPaneSet) + 0x10, 1), CTextPaneSet_ctor, CTextPaneSet_dtor, sizeof(TextPaneSet), 2);
    memset(self->textPanes, 0, 2 * sizeof(TextPaneSet));
    {
        PaneNodeNames nodeNames = lbl_803B3B18;
        ResNode node = NULL;

        for (i = 0; i < 2; i++) {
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
    {
        /* 0-7 titles of the chapters, 8-15 and 16-23 their subtitles (for the first and the second way through the story). */
        TextId titleIds[24] = {
            {21, 0, 3000},
            {21, 0, 3001},
            {21, 0, 3002},
            {21, 0, 3003},
            {21, 0, 3004},
            {21, 0, 3005},
            {21, 0, 3006},
            {21, 0, 3007},
            {28, 0, 3100},
            {28, 0, 3102},
            {28, 0, 3103},
            {28, 0, 3104},
            {28, 0, 3105},
            {28, 0, 3107},
            {28, 0, 3109},
            {28, 0, 3110},
            {28, 0, 3101},
            {28, 0, 3102},
            {28, 0, 3103},
            {28, 0, 3104},
            {28, 0, 3106},
            {28, 0, 3108},
            {28, 0, 3109},
            {28, 0, 3111},
        };

        textData = gTextData;
        if (textData != NULL) {
            for (i = 0; i < 24; i++) {
                self->titles[i] = TextData_GetText(gTextData, titleIds[i].file, titleIds[i].group, titleIds[i].id);
            }
        }
    }
    {
        /* Names of the places where the races are held. */
        TextId placeIds[13] = {
            {6, 0, 1000},
            {6, 0, 1001},
            {6, 0, 1002},
            {6, 0, 1003},
            {6, 0, 1004},
            {6, 0, 1005},
            {6, 0, 1006},
            {6, 0, 1007},
            {6, 0, 1008},
            {6, 0, 1009},
            {6, 0, 1010},
            {6, 0, 1011},
            {6, 0, 1012},
        };

        if (textData != NULL) {
            for (i = 0; i < 13; i++) {
                self->placeNames[i] = TextData_GetText(gTextData, placeIds[i].file, placeIds[i].group, placeIds[i].id);
            }
        }
    }
    /* The button guide. */
    guide = operator_new(0x2C, 1);
    if (guide != NULL) {
        guide = CButtonGuide_ctor(guide, 9, menuData);
    }
    self->guide = (CButtonGuide *)guide;
    CButtonGuide_SetPos(self->guide, &self->guidePos);
    CButtonGuide_SetWide(self->guide, g_graphics->widescreen);
}
