/* game/menu/tune_dekki_tune_menu_view__800D5128.c: CDekkiTuneMenuView_Create. Belongs to game/menu/tune_dekki_tune_menu_view.c, kept apart because its declarations differ from its neighbours'. */
/* 800D5128 size 0x470 tested: menu archive, 5 e_m13 buttons with texts | live: off: no model pointers, screen black */
#include "wb/menu.h"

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
extern const char lbl_803B1520[4]; /* "ref" */
extern const char lbl_803B1524[4]; /* "ref" */

/* the wrapper class only holds the pointer; its methods check it on every use */
typedef ResNodeData *ResNode;

static inline ResNodeData *ResNode_ref(ResNode *self) {
    if (*self == NULL) {
        Panic__Q24nw4r2dbFPCciPCce(lbl_80267C48, 0x2C, lbl_80267C2C, lbl_803B11B0, lbl_803B1520);
    }
    return *self;
}

/* the const version in the original: same text, other copies of the strings */
static inline ResNodeData *ResNode_constRef(const ResNode *self) {
    if (*self == NULL) {
        Panic__Q24nw4r2dbFPCciPCce(lbl_80268290, 0x2C, lbl_80268274, lbl_803B11B0, lbl_803B1524);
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

typedef struct TuneMenuView {
    /* 0x000 */ void *buttonModels[5];
    /* 0x014 */ void *iconModels[5];
    /* 0x028 */ void *anims[5 * 6];
    /* 0x0A0 */ void *res;
    /* 0x0A4 */ u8 unkA4[4];
    /* 0x0A8 */ Vec3f buttonPos[5];
    /* 0x0E4 */ u8 unkE4[0x20];
    /* 0x104 */ s32 visible;
    /* 0x108 */ Vec3f textPos[10];
    /* 0x180 */ Vec3f textSize[10];
    /* 0x1F8 */ s32 fontKind[10];
    /* 0x220 */ s32 textAlign[10]; /* 0 left, 2 centre */
    /* 0x248 */ const char *texts[10]; /* the last five are the help lines */
    /* 0x270 */ Vec3f scale;
    /* 0x27C */ CButtonGuide *buttonGuide;
    /* 0x280 */ void *newMark;
    /* 0x284 */ u8 hasNewCard;
} TuneMenuView;

extern GraphicsSystem *g_graphics;
extern void *gMenuData;
extern void *gLayoutText;
extern const s32 lbl_8026F610[6]; /* how each button animation is applied */

void *operator_new(u32 size, s32 heap);
void *memset(void *dst, s32 value, u32 size);
void *memcpy(void *dst, const void *src, u32 size);
void *MenuData_GetFile(void *self, s32 index);
void *G3dResource_ctor(void *self, void *file);
void *G3dResource_GetResTexByName(void *self, const char *name);
void *Model_ctorResByName(void *self, void *res, const char *name);
void Model_BindTexture(void *self, void **texture);
void Model_ClearOutlineIds(void *self);
s32 Model_FindNode(void *self, const char *name, ResNode *node);
void LayoutText_ParseName(void *self, const char *name, s32 *fontKind, s32 *textAlign);
void *Anm_ctorName(void *self, void *res, void *model, s32 kind, const char *name, s32 loop);
void CDekkiTuneMenuView_SetButtonState(TuneMenuView *self, s32 button, s32 state);
void *CButtonGuide_ctor(void *self, s32 kind, void *menuData);
void CButtonGuide_SetPos(CButtonGuide *self, const Vec3f *pos);
void CButtonGuide_SetWide(CButtonGuide *self, s32 wide);
void *CNewMark_ctor(void *self, void *menuData);

static const char sButtonTex[16] = "main01_06";
static const char sButtonAnmNames[6][0x40] = {"m32_01", "m32_02", "m32_03", "m32_01", "m32_02", "m32_03"};
static const char sButtonModelNames[5][0x10] = {"e_m13", "e_m13", "e_m13", "e_m13", "e_m13"};
static const char sButtonNodeNames[5][0x10] = {"Model1", "Model2", "Model3", "Model4", "Model5"};
static const char *sButtonTexName = sButtonTex;
static const char *sLayoutName = "e0000";
static const char *sGuideNodeName = "BtnHelp";

/* Builds the view of the deck tuning menu from its layout archive: five buttons with their text positions and
 * animations, the button guide and the NEW mark. */
void CDekkiTuneMenuView_Create(TuneMenuView *self, void *menuData) {
    ResNode child;
    s32 i, j;
    void *file;
    void *res;
    void *texture;
    void *guide;
    void *newMark;

    self->visible = 0;
    file = MenuData_GetFile(menuData, 0);
    res = operator_new(4, 1);
    if (res != NULL) {
        res = G3dResource_ctor(res, file);
    }
    self->res = res;
    texture = G3dResource_GetResTexByName(res, sButtonTexName);
    /* five menu buttons */
    for (i = 0; i < 5; i++) {
        void *model = operator_new(0x34, 1);
        ResNode node;

        if (model != NULL) {
            model = Model_ctorResByName(model, self->res, sButtonModelNames[i]);
        }
        self->buttonModels[i] = model;
        Model_BindTexture(self->buttonModels[i], &texture);
        Model_ClearOutlineIds(self->buttonModels[i]);
        model = operator_new(0x34, 1);
        if (model != NULL) {
            model = Model_ctorResByName(model, self->res, sLayoutName);
        }
        self->iconModels[i] = model;
        node = NULL;
        /* a layout node gives the button position, its child node the text position and size */
        if (Model_FindNode(self->iconModels[i], sButtonNodeNames[i], &node)) {
            ResNode_GetTranslate(&node, &self->buttonPos[i]);
            ResNode_GetChild(&node, &child);
            if (child != NULL) {
                const char *childName = ResNode_GetName(&child);
                char name[0x40];

                memset(name, 0, sizeof(name));
                memcpy(name, childName, sizeof(name));
                if (childName != NULL) {
                    ResNode_GetTranslate(&child, &self->textPos[i]);
                    ResNode_GetScale(&child, &self->textSize[i]);
                    /* the text position is relative to the button */
                    self->textPos[i].x = self->buttonPos[i].x + self->textPos[i].x;
                    self->textPos[i].z = self->buttonPos[i].z + self->textPos[i].z;
                    /* font and alignment are written in the name of the node */
                    LayoutText_ParseName(gLayoutText, name, &self->fontKind[i], &self->textAlign[i]);
                }
            }
        }
    }
    for (i = 0; i < 5; i++) {
        for (j = 0; j < 6; j++) {
            /* six animations for each button */
            s32 index = j + i * 6;
            void *anm = operator_new(0x28, 1);

            if (anm != NULL) {
                anm = Anm_ctorName(anm, self->res, self->buttonModels[i], lbl_8026F610[j], sButtonAnmNames[j], 0);
            }
            self->anims[index] = anm;
        }
    }
    for (i = 0; i < 5; i++) {
        /* all buttons start as not chosen */
        CDekkiTuneMenuView_SetButtonState(self, i, 1);
    }
    /* button guide at the place of its layout node */
    guide = operator_new(0x2C, 1);
    if (guide != NULL) {
        guide = CButtonGuide_ctor(guide, 0, gMenuData);
    }
    self->buttonGuide = guide;
    {
        ResNode guideNode = NULL;
        Vec3f guidePos;

        Model_FindNode(self->iconModels[0], sGuideNodeName, &guideNode);
        guidePos = ResNode_ref(&guideNode)->translate;
        CButtonGuide_SetPos(self->buttonGuide, &guidePos);
    }
    CButtonGuide_SetWide(self->buttonGuide, g_graphics->widescreen);
    /* NEW mark, hidden at first */
    newMark = operator_new(0x34, 1);
    if (newMark != NULL) {
        newMark = CNewMark_ctor(newMark, gMenuData);
    }
    self->newMark = newMark;
    self->hasNewCard = 0;
}
