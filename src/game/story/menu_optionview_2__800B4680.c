/* game/story/menu_optionview_2__800B4680.c: OptionEditView_Load. Belongs to game/story/menu_optionview_2.c, kept apart because its declarations differ from its neighbours'. */
/* 800B4680 size 0x71C tested: loads brres models/anims and layout nodes; class name invented | live: models set after it */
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
extern const char lbl_803B13C0[4]; /* "ref" */
extern const char lbl_803B13C4[4]; /* "ref" */

/* the wrapper class only holds the pointer; its methods check it on every use */
typedef ResNodeData *ResNode;

static inline ResNodeData *ResNode_ref(ResNode *self) {
    if (*self == NULL) {
        Panic__Q24nw4r2dbFPCciPCce(lbl_80267C48, 0x2C, lbl_80267C2C, lbl_803B11B0, lbl_803B13C0);
    }
    return *self;
}

/* the const version in the original: same text, other copies of the strings */
static inline ResNodeData *ResNode_constRef(const ResNode *self) {
    if (*self == NULL) {
        Panic__Q24nw4r2dbFPCciPCce(lbl_80268290, 0x2C, lbl_80268274, lbl_803B11B0, lbl_803B13C4);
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

typedef struct CButtonGuide CButtonGuide;
typedef struct Graphics {
    u8 unk0[0x18];
    u8 isWide; /* 0x18 */
} Graphics;
typedef struct OptionEditView {
    void *models[7]; /* 0x000 */
    void *layoutModels[7]; /* 0x01C: scene model whose nodes hold the places */
    StoryVec3 modelPos[7]; /* 0x038 */
    void *anims[24]; /* 0x08C */
    void *res; /* 0x0EC */
    u8 unkF0[0x1C];
    s32 ready; /* 0x10C */
    StoryVec3 textPos[9]; /* 0x110 */
    StoryVec3 textSize[9]; /* 0x17C */
    s32 fontSize[9]; /* 0x1E8 */
    s32 textAlign[9]; /* 0x20C */
    u8 unk230[0x28];
    f32 wideScale; /* 0x258: 0.75 on a wide screen */
    StoryVec3 newMarkOffset; /* 0x25C: place of a mark from its button */
    void *newMarks[2]; /* 0x268 */
    u8 isNew[2]; /* 0x270: a part for the rider, for the D-Wheel, not looked at yet */
} OptionEditView;
static s32 sAnmKind[6] = {2, 0, 2, 0, 2, 0};
static char sAnmName[6][0x40] = {"m32_01", "m32_01", "m32_02", "m32_02", "m32_04", "m32_04"};
static char sModelName[7][0x10] = {"F_m01", "F_m01", "F_m01", "F_m01", "F_m02", "Btn3A", "C_btn3A"};
static char sNodeName[7][0x10] = {"Model28", "Model29", "Model30", "Model31", "Model5", "BtnHelp", "BtnHelp"};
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

typedef struct SaveSlot {
    u8 unk0[0x9CC];
    s32 newEditParts[4]; /* 0x9CC: one bit per part, two words for the rider, two for the D-Wheel */
} SaveSlot;
extern void *gGameData;
extern void *gMenuData;
SaveSlot *GameData_GetActiveSlot(void *self);
void *CNewMark_ctor(void *self, void *menuData);
void CNewMark_SetWide(void *self, s32 wide);

/* Builds the profile edit page: four buttons with texts and animations, the button help, and the NEW marks that
 * show unseen parts for the character and for the Duel Runner. */
void OptionEditView_Load(OptionEditView *self, void *menuData) {
    ResNode child;
    s32 isWide = 0;
    s32 i, j;
    void *file;
    void *res;
    void *texture;
    void *helpTexture;
    SaveSlot *slot;

    self->wideScale = 1.0f;
    /* The NEW mark sits to the left of its button. */
    self->newMarkOffset.x = -110.0f;
    self->newMarkOffset.y = 0.0f;
    self->newMarkOffset.z = 0.0f;
    if (g_graphics->isWide != 0) {
        isWide = 1;
        /* On a 16:9 picture everything is narrowed to 75 percent. */
        self->wideScale = 0.75f;
    }
    self->newMarkOffset.x *= self->wideScale;
    self->ready = 0;
    /* Open the layout file of the menu. */
    file = MenuData_GetFile(menuData, 0);
    res = operator_new(4, 1);
    if (res != NULL) {
        res = G3dResource_ctor(res, file);
    }
    self->res = res;
    /* This texture is bound to every model below. */
    texture = G3dResource_GetResTexByName(res, "main01_06");
    for (i = 0; i < 7; i++) {
        /* The model that is drawn. */
        void *model = operator_new(0x34, 1);
        ResNode node;

        if (model != NULL) {
            model = Model_ctorResByName(model, self->res, sModelName[i]);
        }
        self->models[i] = model;
        /* The two help models also get another texture. */
        if (i >= 5) {
            helpTexture = G3dResource_GetResTexByName(self->res, "main01_08");
            Model_BindTexture(self->models[i], &helpTexture);
        }
        Model_BindTexture(self->models[i], &texture);
        Model_ClearOutlineIds(self->models[i]);
        model = operator_new(0x34, 1);
        if (model != NULL) {
            model = Model_ctorResByName(model, self->res, "F8000");
        }
        self->layoutModels[i] = model;
        node = NULL;
        /* The second model is only read: its nodes tell where things go. */
        if (Model_FindNode(self->layoutModels[i], sNodeName[i], &node)) {
            ResNode_GetTranslate(&node, &self->modelPos[i]);
            if (isWide) {
                /* Pull x towards 320, the middle of the 640 wide screen. */
                self->modelPos[i].x = self->wideScale * (self->modelPos[i].x - 320.0f) + 320.0f;
            }
            /* The child node describes the text: place, size (its scale) and, in its name, font size and alignment. */
            ResNode_GetChild(&node, &child);
            /* The help models have no text. */
            if (child != NULL && i < 5) {
                const char *name = ResNode_GetName(&child);
                char text[0x40];

                memset(text, 0, 0x40);
                memcpy(text, name, 0x40);
                if (name != NULL) {
                    ResNode_GetTranslate(&child, &self->textPos[i]);
                    ResNode_GetScale(&child, &self->textSize[i]);
                    self->textPos[i].x = self->wideScale * self->textPos[i].x + self->modelPos[i].x;
                    self->textPos[i].z = self->modelPos[i].z + self->textPos[i].z;
                    LayoutText_ParseName(gLayoutText, text, &self->fontSize[i], &self->textAlign[i]);
                    if (isWide) {
                        self->textSize[i].x *= self->wideScale;
                    }
                }
            }
        }
    }
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 6; j++) {
            /* Six animations per button: two each for selected, idle and pressed. */
            s32 index = j + i * 6;
            void *anm = operator_new(0x28, 1);

            if (anm != NULL) {
                anm = Anm_ctorName(anm, self->res, self->models[i], sAnmKind[j], sAnmName[j], 1);
            }
            self->anims[index] = anm;
        }
    }
    slot = GameData_GetActiveSlot(gGameData);
    /* 45 bits per kind say which parts have not been seen yet. The first two words are for the character. */
    memset(self->isNew, 0, 2);
    for (i = 0; i < 45; i++) {
        s32 word = i / 32;

        if ((1 << (i - word * 32)) & slot->newEditParts[word]) {
            self->isNew[0] = 1;
            break;
        }
    }
    for (i = 0; i < 45; i++) {
        /* The next two words are for the Duel Runner. The shift can be negative; the processor only looks at its low bits, so the right bit is still tested. */
        s32 word = i / 32 + 2;

        if ((1 << (i - word * 32)) & slot->newEditParts[word]) {
            self->isNew[1] = 1;
            break;
        }
    }
    for (i = 0; i < 2; i++) {
        /* One mark for each kind. */
        void *mark = operator_new(0x34, 1);

        if (mark != NULL) {
            mark = CNewMark_ctor(mark, gMenuData);
        }
        self->newMarks[i] = mark;
        CNewMark_SetWide(self->newMarks[i], g_graphics->isWide);
    }
}
