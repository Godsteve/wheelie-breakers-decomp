/* game/story/menu_optionview_2__800B5820.c: OptionDsLinkView_Load. Belongs to game/story/menu_optionview_2.c, kept apart because its declarations differ from its neighbours'. */
/* 800B5820 size 0x5F0 tested: loads brres models/anims and layout nodes; texts "WCS 2009" Link-up, waiting for a Nintendo DS; class name invented | live: models set after it */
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
extern const char lbl_803B13C8[4]; /* "ref" */
extern const char lbl_803B13CC[4]; /* "ref" */

/* the wrapper class only holds the pointer; its methods check it on every use */
typedef ResNodeData *ResNode;

static inline ResNodeData *ResNode_ref(ResNode *self) {
    if (*self == NULL) {
        Panic__Q24nw4r2dbFPCciPCce(lbl_80267C48, 0x2C, lbl_80267C2C, lbl_803B11B0, lbl_803B13C8);
    }
    return *self;
}

/* the const version in the original: same text, other copies of the strings */
static inline ResNodeData *ResNode_constRef(const ResNode *self) {
    if (*self == NULL) {
        Panic__Q24nw4r2dbFPCciPCce(lbl_80268290, 0x2C, lbl_80268274, lbl_803B11B0, lbl_803B13CC);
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

static inline void ResNode_GetNext(ResNode *self, ResNode *next) {
    ResNodeData *data = ResNode_constRef(self);

    if (data->toNext != 0) {
        ResNode_Init(next, (u8 *)data + data->toNext);
    } else {
        ResNode_Init(next, NULL);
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

typedef struct Graphics {
    u8 unk0[0x18];
    u8 isWide;                  /* 0x18 */
} Graphics;
typedef struct DsLinkView {
    void *models[7];            /* 0x000 */
    void *layoutModels[2];      /* 0x01C carry the positions of the models as nodes */
    StoryVec3 modelPos[7];      /* 0x024 */
    void *anims[2];             /* 0x078 for the button and the message window */
    s32 state;                  /* 0x080 */
    StoryVec3 textPos[5];       /* 0x084 */
    StoryVec3 textSize[5];      /* 0x0C0 */
    s32 textFont[5];            /* 0x0FC */
    s32 textAlign[5];           /* 0x110: 0 left, 2 centre */
    const char *texts[5];       /* 0x124 */
    s32 unk138[3];
    u8 showHelp;                /* 0x144 */
    f32 modelScale;             /* 0x148: 0.75 on a wide screen */
} DsLinkView;
static const char sAnmName[2][0x40] = {"F_m06_01", "m32_01"};
static char sModelName[7][0x10] = {"F_m02", "F_m06", "F_m01", "btn1b", "C_btn1B", "btn1c", "C_btn1C"};
static char sNodeName[7][0x10] = {"Model12", "Model13", "Model17", "BtnHelp", "BtnHelp", "BtnHelp", "BtnHelp"};
extern Graphics *g_graphics;
extern void *gLayoutText;
void *operator_new(u32 size, s32 heap);
void *MenuData_GetFile(void *menuData, s32 index);
void *Model_ctorFileByName(void *self, void *file, const char *name);
void Model_ClearOutlineIds(void *model);
s32 Model_FindNode(void *model, const char *name, ResNode *node);
void *AnmSet_ctorName(void *self, void *file, void *model, const char *name, s32 loop);
void LayoutText_ParseName(void *self, const char *name, s32 *fontSize, s32 *align);
void *memset(void *dst, s32 value, u32 size);
void *memcpy(void *dst, const void *src, u32 size);

/* Creates the models of the screen. The two layout models give the places of the models; the places of the texts
 * come from the first one. */
void OptionDsLinkView_Load(DsLinkView *self, void *menuData) {
    ResNode child;
    s32 isWide = 0;
    s32 count;
    s32 i, j;
    void *file;
    void *model;
    void *anm;

    self->modelScale = 1.0f;
    if (g_graphics->isWide != 0) {
        isWide = 1;
        self->modelScale = 0.75f;
    }
    self->state = 0;
    file = MenuData_GetFile(menuData, 0);
    count = 0;
    model = operator_new(0x34, 1);
    if (model != NULL) {
        model = Model_ctorFileByName(model, file, "F6000");
    }
    self->layoutModels[0] = model;
    model = operator_new(0x34, 1);
    if (model != NULL) {
        model = Model_ctorFileByName(model, file, "F6110");
    }
    self->layoutModels[1] = model;
    for (i = 0; i < 7; i++) {
        void *model = operator_new(0x34, 1);
        ResNode node;
        s32 layout;

        if (model != NULL) {
            model = Model_ctorFileByName(model, file, sModelName[i]);
        }
        self->models[i] = model;
        Model_ClearOutlineIds(self->models[i]);
        node = NULL;
        layout = 0;
        if (i >= 5) {
            layout = 1;
        }
        if (Model_FindNode(self->layoutModels[layout], sNodeName[i], &node)) {
            ResNode_GetTranslate(&node, &self->modelPos[i]);
            if (isWide) {
                self->modelPos[i].x = self->modelScale * (self->modelPos[i].x - 320.0f) + 320.0f;
            }
            ResNode_GetChild(&node, &child);
            if (child != NULL) {
                if (i == 0) {
                    /* the message and the title */
                    for (j = 0; j < 2; j++) {
                        const char *name = ResNode_GetName(&child);
                        char text[0x40];

                        memset(text, 0, 0x40);
                        memcpy(text, name, 0x40);
                        if (name != NULL) {
                            ResNode_GetTranslate(&child, &self->textPos[count]);
                            ResNode_GetScale(&child, &self->textSize[count]);
                            self->textPos[count].x = self->modelScale * self->textPos[count].x + self->modelPos[i].x;
                            self->textPos[count].z = self->modelPos[i].z + self->textPos[count].z;
                            LayoutText_ParseName(gLayoutText, text, &self->textFont[count], &self->textAlign[count]);
                            if (isWide) {
                                self->textSize[count].x *= self->modelScale;
                            }
                            count++;
                        }
                        ResNode_GetNext(&child, &child);
                        if (child == NULL) {
                            break;
                        }
                    }
                } else if (i == 3) {
                    const char *name = ResNode_GetName(&child);
                    char text[0x40];

                    memset(text, 0, 0x40);
                    memcpy(text, name, 0x40);
                    if (name != NULL) {
                        ResNode_GetTranslate(&child, &self->textPos[count]);
                        ResNode_GetScale(&child, &self->textSize[count]);
                        self->textPos[count].x = self->modelScale * self->textPos[count].x + self->modelPos[i].x;
                        self->textPos[count].z = self->modelPos[i].z + self->textPos[count].z;
                        LayoutText_ParseName(gLayoutText, text, &self->textFont[count], &self->textAlign[count]);
                        if (isWide) {
                            self->textSize[count].x *= self->modelScale;
                        }
                        count++;
                    }
                }
            }
        }
    }
    anm = operator_new(0x28, 1);
    if (anm != NULL) {
        anm = AnmSet_ctorName(anm, file, self->models[1], sAnmName[0], 1);
    }
    self->anims[0] = anm;
    anm = operator_new(0x28, 1);
    if (anm != NULL) {
        anm = AnmSet_ctorName(anm, file, self->models[3], sAnmName[1], 1);
    }
    self->anims[1] = anm;
}
