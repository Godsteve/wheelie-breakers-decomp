/* game/story/menu_grandprixview.c  0x800C0BFC-0x800C1308. File name and borders are suggestions; see docs/regions/story.md. */
#include "wb/story.h"

void *Anm_dtor(void *arg0, s32 arg1);
s32 *CButtonGuide_dtor(s32 *arg0, s32 arg1);
s32 CNewMark_dtor(s32 arg0, s32 arg1);
s32 *G3dResource_dtor(s32 *arg0, s32 arg1);
void GrandprixView_ctor(void);
void *GrandprixView_dtor(void *self, s32 flag);
void *Model_dtor(void *arg0, s32 arg1);
void __dl__FPv(s32 arg0);

/* 800C0BFC size 0x4 likely: called right after new; class name invented | live: ran only where expected */
void GrandprixView_ctor(void) {

}

/* 800C0C00 size 0x134 tested: frees models, anims and resource file; class name invented | live: off: the object is not taken apart when the screen is left (members and memory stay) */
/* Destructor of the Grand Prix menu view. Frees everything the object owns; the memory of the object itself is
 * freed only when the flag is above 0. */
void *GrandprixView_dtor(void *self, s32 flag) {
    void *newMarkSlot;
    void *animSlot;
    void *modelSlot;
    void *anim;
    void *layoutModel;
    void *model;
    s32 k;
    s32 j;
    s32 i;
    s32 newMark;
    s32 *guide;
    s32 *resource;

    if (self != NULL) {
        /* Free 53 models (+0) and the models that were only read for the layout (+D4). */
        modelSlot = self;
        i = 0;
        do {
            model = M2C_FIELD(modelSlot, void **, 0);
            if (model != NULL) {
                Model_dtor(model, 1);
                M2C_FIELD(modelSlot, void **, 0) = NULL;
            }
            layoutModel = M2C_FIELD(modelSlot, void **, 0xD4);
            if (layoutModel != NULL) {
                Model_dtor(layoutModel, 1);
                M2C_FIELD(modelSlot, void **, 0xD4) = NULL;
            }
            i += 1;
            modelSlot += 4;
        } while (i < 0x35);
        /* Free 24 animations (+1A8). */
        animSlot = self;
        j = 0;
        do {
            anim = M2C_FIELD(animSlot, void **, 0x1A8);
            if (anim != NULL) {
                Anm_dtor(anim, 1);
                M2C_FIELD(animSlot, void **, 0x1A8) = NULL;
            }
            j += 1;
            animSlot += 4;
        } while (j < 0x18);
        /* Then the layout file (+208), the button guide (+638). */
        resource = M2C_FIELD(self, s32 **, 0x208);
        if (resource != NULL) {
            G3dResource_dtor(resource, 1);
            M2C_FIELD(self, s32 **, 0x208) = NULL;
        }
        guide = M2C_FIELD(self, s32 **, 0x638);
        if (guide != NULL) {
            CButtonGuide_dtor(guide, 1);
            M2C_FIELD(self, s32 **, 0x638) = NULL;
        }
        /* Free 4 NEW marks (+640). */
        newMarkSlot = self;
        k = 0;
        do {
            newMark = M2C_FIELD(newMarkSlot, s32 *, 0x640);
            if (newMark != 0) {
                CNewMark_dtor(newMark, 1);
                M2C_FIELD(newMarkSlot, s32 *, 0x640) = 0;
            }
            k += 1;
            newMarkSlot += 4;
        } while (k < 4);
        if (flag > 0) {
            __dl__FPv((s32) self);
        }
    }
    return self;
}

/* 800C0D34 size 0x5D4 tested: loads brres models/anims and layout nodes; class name invented | live: off: 0 model pointers in the object, nothing drawn */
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
extern const char lbl_803B14A0[4]; /* "ref" */
extern const char lbl_803B14A4[4]; /* "ref" */

/* the wrapper class only holds the pointer; its methods check it on every use */
typedef ResNodeData *ResNode;

static inline ResNodeData *ResNode_ref(ResNode *self) {
    if (*self == NULL) {
        Panic__Q24nw4r2dbFPCciPCce(lbl_80267C48, 0x2C, lbl_80267C2C, lbl_803B11B0, lbl_803B14A0);
    }
    return *self;
}

/* the const version in the original: same text, other copies of the strings */
static inline ResNodeData *ResNode_constRef(const ResNode *self) {
    if (*self == NULL) {
        Panic__Q24nw4r2dbFPCciPCce(lbl_80268290, 0x2C, lbl_80268274, lbl_803B11B0, lbl_803B14A4);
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
typedef struct CupView {
    void *models[53];           /* 0x000 the first four are the buttons */
    void *layoutModels[53];     /* 0x0D4 carry the position of each model as a node */
    Anm *anims[24];             /* 0x1A8 six per button */
    void *res;                  /* 0x208 */
    StoryVec3 modelPos[52];     /* 0x20C */
    StoryVec3 guidePos;         /* 0x47C the last node */
    u8 unk488[0x18];
    s32 cursor;                 /* 0x4A0 */
    s32 visible;                /* 0x4A4 */
    StoryVec3 textPos[8];       /* 0x4A8 */
    StoryVec3 textSize[8];      /* 0x508 */
    s32 fontSize[8];            /* 0x568 */
    s32 textAlign[8];           /* 0x588 */
    const char *texts[8];       /* 0x5A8 */
    s32 isCupCleared[4];        /* 0x5C8 */
    s32 isCupOpen[4];           /* 0x5D8 */
    s32 isStageCleared[4][5];   /* 0x5E8 */
    CButtonGuide *guide;        /* 0x638 */
    f32 widthScale;             /* 0x63C 0.75 in widescreen */
    void *newMarks[4];          /* 0x640 */
    u8 isNew[16];               /* 0x650 */
} CupView;
static s32 sAnmKind[6] = {2, 0, 2, 0, 2, 0};
static char sAnmName[6][0x40] = {"m32_01", "m32_01", "m32_02", "m32_02", "m32_03", "m32_03"};
static char sModelName[53][0x10] = {"m51", "m51", "m51", "m51", "m52", "m56", "m53", "m56", "m54", "m56", "m55", "m56", "m57", "m58", "m57", "m58", "m57", "m58", "m57", "m58", "m57", "m58", "m57", "m58", "m57", "m58", "m57", "m58", "m57", "m58", "m57", "m58", "m57", "m58", "m57", "m58", "m57", "m58", "m57", "m58", "m57", "m58", "m57", "m58", "m57", "m58", "m57", "m58", "m57", "m58", "m57", "m58", "Btn3A"};
static char sNodeName[53][0x10] = {"Model6", "Model7", "Model8", "Model9", "Model10", "Model10", "Model11", "Model11", "Model12", "Model12", "Model13", "Model13", "Model14", "Model14", "Model15", "Model15", "Model16", "Model16", "Model17", "Model17", "Model18", "Model18", "Model19", "Model19", "Model20", "Model20", "Model21", "Model21", "Model22", "Model22", "Model23", "Model23", "Model24", "Model24", "Model25", "Model25", "Model26", "Model26", "Model27", "Model27", "Model28", "Model28", "Model29", "Model29", "Model30", "Model30", "Model31", "Model31", "Model32", "Model32", "Model33", "Model33", "BtnHelp"};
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
    u8 unk0[0x9C0];
    u32 newCups;                /* 0x9C0 one bit per cup that was not shown yet */
} SaveSlot;
typedef struct GameData {
    u8 unk0[0x7B35];
    u8 modified;                /* 0x7B35 */
} GameData;
extern GameData *gGameData;
extern void *gMenuData;
SaveSlot *GameData_GetActiveSlot(GameData *self);
void *CNewMark_ctor(void *self, void *menuData);

/* Builds the Grand Prix menu: 53 models, of which the first four are the buttons of the cups, the button guide,
 * and the NEW marks for cups the player has not looked at yet. */
void GrandprixView_Load(CupView *self, void *menuData) {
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
    s32 cup;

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
    for (i = 0; i < 53; i++) {
        /* The model that is drawn. */
        void *model = operator_new(0x34, 1);
        ResNode node;

        if (model != NULL) {
            model = Model_ctorResByName(model, self->res, sModelName[i]);
        }
        self->models[i] = model;
        Model_BindTexture(self->models[i], &texture);
        /* The last model is only the place of the button guide. */
        if (i == 52) {
            helpTexture = G3dResource_GetResTexByName(self->res, "main01_08");
            Model_BindTexture(self->models[i], &helpTexture);
        }
        Model_ClearOutlineIds(self->models[i]);
        model = operator_new(0x34, 1);
        if (model != NULL) {
            model = Model_ctorResByName(model, self->res, "b5000");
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
            /* Only the first five models have a text place. */
            if (i <= 4) {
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
    for (i = 0; i < 4; i++) {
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
    /* The button guide. */
    guide = operator_new(0x2C, 1);
    if (guide != NULL) {
        guide = CButtonGuide_ctor(guide, 0, menuData);
    }
    self->guide = (CButtonGuide *)guide;
    CButtonGuide_SetPos(self->guide, &self->guidePos);
    CButtonGuide_SetWide(self->guide, g_graphics->widescreen);
    slot = GameData_GetActiveSlot(gGameData);
    memset(self->isNew, 0, 4);
    bit = 1;
    /* One bit per cup. 16 bits are tested, although there are only four cups. */
    for (cup = 0; cup < 16; cup++) {
        if (slot->newCups & bit) {
            self->isNew[cup] = 1;
        }
        bit <<= 1;
    }
    /* The cursor starts on the first cup, so it counts as seen at once. */
    if (self->isNew[0]) {
        slot->newCups &= ~1;
        gGameData->modified = 1;
    }
    for (i = 0; i < 4; i++) {
        /* One mark for each cup. */
        void *mark = operator_new(0x34, 1);

        if (mark != NULL) {
            mark = CNewMark_ctor(mark, gMenuData);
        }
        self->newMarks[i] = mark;
    }
}
#pragma pop
