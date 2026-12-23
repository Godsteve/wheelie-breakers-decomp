/* game/story/menu_tuneupview__800B7164.c: TuneUpView_Load. Belongs to game/story/menu_tuneupview.c, kept apart because its declarations differ from its neighbours'. */
/* 800B7164 size 0x714 tested: loads brres models/anims and layout nodes; class name invented | live: models set after it */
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
extern const char lbl_803B13E0[4]; /* "ref" */
extern const char lbl_803B13E4[4]; /* "ref" */

/* the wrapper class only holds the pointer; its methods check it on every use */
typedef ResNodeData *ResNode;

static inline ResNodeData *ResNode_ref(ResNode *self) {
    if (*self == NULL) {
        Panic__Q24nw4r2dbFPCciPCce(lbl_80267C48, 0x2C, lbl_80267C2C, lbl_803B11B0, lbl_803B13E0);
    }
    return *self;
}

/* the const version in the original: same text, other copies of the strings */
static inline ResNodeData *ResNode_constRef(const ResNode *self) {
    if (*self == NULL) {
        Panic__Q24nw4r2dbFPCciPCce(lbl_80268290, 0x2C, lbl_80268274, lbl_803B11B0, lbl_803B13E4);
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
typedef struct TuneUpMenuView {
    void *models[7];            /* 0x000 the first six are the buttons */
    void *layoutModels[7];      /* 0x01C carry the position of each model as a node */
    Anm *anims[36];             /* 0x038 six per button */
    void *res;                  /* 0x0C8 */
    StoryVec3 modelPos[6];      /* 0x0CC */
    StoryVec3 guidePos;         /* 0x114 the last node */
    u8 unk120[0x24];
    s32 visible;                /* 0x144 */
    StoryVec3 textPos[12];      /* 0x148 */
    StoryVec3 textSize[12];     /* 0x1D8 */
    s32 fontSize[12];           /* 0x268 */
    s32 textAlign[12];          /* 0x298 */
    const char *texts[12];      /* 0x2C8 */
    CButtonGuide *guide;        /* 0x2F8 */
    f32 widthScale;             /* 0x2FC 0.75 in widescreen */
    void *newMarks[3];          /* 0x300 */
    u8 isNew[3];                /* 0x30C decks, bikes, cards */
} TuneUpMenuView;
static s32 sAnmKind[6] = {2, 0, 2, 0, 2, 0};
static char sAnmName[6][0x40] = {"m32_01", "m32_01", "m32_02", "m32_02", "m32_03", "m32_03"};
static char sModelName[7][0x10] = {"e_m13", "e_m13", "e_m13", "e_m13", "e_m13", "e_m13", "Btn3A"};
static char sNodeName[7][0x10] = {"Model1", "Model2", "Model3", "Model4", "Model5", "Model6", "BtnHelp"};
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

typedef struct SaveSlot {
    u8 unk0[0x9B8];
    u32 newBikes;               /* 0x9B8 one bit per bike not looked at yet */
    u32 newParts;               /* 0x9BC */
    u8 unk9C0[0x1C];
    u32 newCards[4];            /* 0x9DC one bit per card not looked at yet */
} SaveSlot;
extern void *gGameData;
extern void *gMenuData;
SaveSlot *GameData_GetActiveSlot(void *self);
void *CNewMark_ctor(void *self, void *menuData);

/* Builds the tune-up menu: six buttons with texts and animations, the button guide, and the NEW marks for
 * decks, Duel Runners and cards. */
void TuneUpView_Load(TuneUpMenuView *self, void *menuData) {
    ResNode child;
    s32 isWide = 0;
    s32 i, j;
    void *file;
    void *res;
    void *texture;
    void *helpTexture;
    void *guide;
    SaveSlot *slot;
    u32 bit;
    u8 word;
    s32 k;
    s32 card;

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
    for (i = 0; i < 7; i++) {
        /* The model that is drawn. */
        void *model = operator_new(0x34, 1);
        ResNode node;

        if (model != NULL) {
            model = Model_ctorResByName(model, self->res, sModelName[i]);
        }
        self->models[i] = model;
        Model_BindTexture(self->models[i], &texture);
        /* Model 6 is only the place of the button guide. */
        if (i == 6) {
            helpTexture = G3dResource_GetResTexByName(self->res, "main01_08");
            Model_BindTexture(self->models[i], &helpTexture);
        }
        Model_ClearOutlineIds(self->models[i]);
        model = operator_new(0x34, 1);
        if (model != NULL) {
            model = Model_ctorResByName(model, self->res, "e0000");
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
            /* The six buttons have a text. */
            if (i != 6) {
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
    for (i = 0; i < 6; i++) {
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
    slot = GameData_GetActiveSlot(gGameData);
    /* Look for things that the player has not seen yet. */
    memset(self->isNew, 0, 3);
    bit = 1;
    /* First mark: ready-made decks. The bit runs out of the word after 32 steps, so only 32 can be found. */
    for (k = 0; k < 45; k++) {
        if (slot->newParts & bit) {
            self->isNew[0] = 1;
            break;
        }
        bit <<= 1;
    }
    bit = 1;
    /* Second mark: Duel Runners. */
    for (k = 0; k < 16; k++) {
        if (slot->newBikes & bit) {
            self->isNew[1] = 1;
        }
        bit <<= 1;
    }
    bit = 1;
    word = 0;
    /* Third mark: cards, one bit each. */
    for (card = 0; card < 126; card++) {
        if (bit & slot->newCards[word]) {
            self->isNew[2] = 1;
            break;
        }
        bit <<= 1;
        /* The bit has run out of the word: go on with the next word. */
        if (bit == 0) {
            bit = 1;
            word++;
        }
    }
    /* The button guide. */
    guide = operator_new(0x2C, 1);
    if (guide != NULL) {
        guide = CButtonGuide_ctor(guide, 0, menuData);
    }
    self->guide = (CButtonGuide *)guide;
    CButtonGuide_SetPos(self->guide, &self->guidePos);
    CButtonGuide_SetWide(self->guide, g_graphics->widescreen);
    for (i = 0; i < 3; i++) {
        /* One mark for each of the three kinds. */
        void *mark = operator_new(0x34, 1);

        if (mark != NULL) {
            mark = CNewMark_ctor(mark, gMenuData);
        }
        self->newMarks[i] = mark;
    }
}
