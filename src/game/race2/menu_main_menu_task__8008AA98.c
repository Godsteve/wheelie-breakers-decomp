/* game/race2/menu_main_menu_task__8008AA98.c: MainMenuDisp_Load. Belongs to game/race2/menu_main_menu_task.c, kept apart because its declarations differ from its neighbours'. */
/* 8008AA98 size 0x70C proven: builds buttons */
#include "wb/race2.h"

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
extern const char lbl_803B1270[4]; /* "ref" */
extern const char lbl_803B1274[4]; /* "ref" */

/* the wrapper class only holds the pointer; its methods check it on every use */
typedef ResNodeData *ResNode;

static inline ResNodeData *ResNode_ref(ResNode *self) {
    if (*self == NULL) {
        Panic__Q24nw4r2dbFPCciPCce(lbl_80267C48, 0x2C, lbl_80267C2C, lbl_803B11B0, lbl_803B1270);
    }
    return *self;
}

/* the const version in the original: same text, other copies of the strings */
static inline ResNodeData *ResNode_constRef(const ResNode *self) {
    if (*self == NULL) {
        Panic__Q24nw4r2dbFPCciPCce(lbl_80268290, 0x2C, lbl_80268274, lbl_803B11B0, lbl_803B1274);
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

typedef struct CButtonGuide CButtonGuide;
typedef struct Graphics {
    u8 unk0[0x18];
    u8 isWide; /* 0x18 */
} Graphics;
/* the main menu: five entries, two button hints and six help pictures */
typedef struct MenuDisp {
    void *model[5]; /* 0x0 */
    void *posModel[5]; /* 0x14 its node holds the place of the model */
    Anm *anm[5][6]; /* 0x28 */
    void *hintModel[2]; /* 0xA0 */
    void *hintPosModel[2]; /* 0xA8 */
    void *helpModel[6]; /* 0xB0 */
    void *helpPosModel[6]; /* 0xC8 */
    Anm *helpAnm[6][2]; /* 0xE0 */
    void *res; /* 0x110 */
    Vec3f pos[5]; /* 0x114 */
    Vec3f hintPos[2]; /* 0x150 */
    Vec3f helpPos[6]; /* 0x168 */
    u8 unk1B0[0x20];
    s32 unk1D0; /* 0x1D0 */
    Vec3f textPos[5]; /* 0x1D4 */
    Vec3f unk210; /* 0x210 */
    Vec3f textSize[5]; /* 0x21C */
    u8 unk258[0xC];
    s32 fontSize[5]; /* 0x264 */
    s32 unk278; /* 0x278 */
    s32 textAlign[5]; /* 0x27C */
    u8 unk290[0x1C];
    CButtonGuide *guide; /* 0x2AC */
    f32 widthScale; /* 0x2B0 0.75 on a wide screen */
} MenuDisp;
static s32 sAnmKind[6] = {2, 0, 2, 0, 2, 0};
static char sAnmName[6][0x40] = {"m32_01", "m32_01", "m32_02", "m32_02", "m32_03", "m32_03"};
static char sNodeName[5][0x10] = {"Model6", "Model7", "Model8", "Model9", "Model10"};
static char sHintNodeName[2][0x10] = {"BtnHelp", ""};
static s32 sUnk208[6] = {12, 12, 12, 12, 12, 12};
static s32 sHelpTextId[6] = {1221, 1222, 1224, 1225, 1226, 1223};
static char sHelpModelName[6][0x40] = {"m38", "m39", "m40", "m41", "m43", "m42"};
static char sHelpTextureName[6][0x40] = {"main01_09", "main01_09", "main01_09", "main01_09", "main01_10", "main01_10"};
static char sHelpAnmName[2][0x40] = {"m38_01", "m38_02"};
static s32 sHelpAnmKind[2] = {2, 2};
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
Anm *Anm_ctorName(void *self, void *res, void *model, s32 kind, const char *name, s32 attach);
void LayoutText_ParseName(void *self, const char *name, s32 *fontSize, s32 *align);
void *CButtonGuide_ctor(void *self, s32 kind, void *menuData);
void CButtonGuide_SetPos(CButtonGuide *self, const Vec3f *pos);
void CButtonGuide_SetWide(CButtonGuide *self, s32 wide);
void *memset(void *dst, s32 value, u32 size);
void *memcpy(void *dst, const void *src, u32 size);

/* Creates the main menu picture: 5 buttons, 2 button help pictures, 6 help pictures, all animations, and the
 * places of everything. On a wide screen all x positions are squeezed to 75% around the middle (320). */
void MainMenuDisp_Load(MenuDisp *self, void *menuData) {
    ResNode child;
    s32 isWide = 0;
    s32 i, j;
    void *file;
    void *res;
    void *texture;
    void *guide;

    self->widthScale = 1.0f;
    /* Factor for the wide screen. */
    if (g_graphics->isWide != 0) {
        isWide = 1;
        self->widthScale = 0.75f;
    }
    self->unk1D0 = 0;
    file = MenuData_GetFile(menuData, 0);
    res = operator_new(4, 1);
    if (res != NULL) {
        res = G3dResource_ctor(res, file);
    }
    self->res = res;
    /* All buttons share one model and one texture. */
    texture = G3dResource_GetResTexByName(res, "main01_06");
    for (i = 0; i < 5; i++) {
        void *model = operator_new(0x34, 1);
        ResNode node;

        if (model != NULL) {
            model = Model_ctorResByName(model, self->res, "H_m01");
        }
        self->model[i] = model;
        Model_BindTexture(self->model[i], &texture);
        Model_ClearOutlineIds(self->model[i]);
        model = operator_new(0x34, 1);
        if (model != NULL) {
            model = Model_ctorResByName(model, self->res, "z3000");
        }
        self->posModel[i] = model;
        node = NULL;
        /* The place of the button comes from a node of a separate model. */
        if (Model_FindNode(self->posModel[i], sNodeName[i], &node)) {
            ResNode_GetTranslate(&node, &self->pos[i]);
            if (isWide) {
                self->pos[i].x = self->widthScale * (self->pos[i].x - 320.0f) + 320.0f;
            }
            ResNode_GetChild(&node, &child);
            /* Its child node gives place and size of the text; letter size and alignment are written in the name of the node. */
            if (child != NULL) {
                const char *name = ResNode_GetName(&child);
                char text[0x40];

                memset(text, 0, 0x40);
                memcpy(text, name, 0x40);
                if (name != NULL) {
                    ResNode_GetTranslate(&child, &self->textPos[i]);
                    ResNode_GetScale(&child, &self->textSize[i]);
                    self->textPos[i].x = self->widthScale * self->textPos[i].x + self->pos[i].x;
                    self->textPos[i].z = self->pos[i].z + self->textPos[i].z;
                    LayoutText_ParseName(gLayoutText, text, &self->fontSize[i], &self->textAlign[i]);
                    if (isWide) {
                        self->textSize[i].x *= self->widthScale;
                    }
                }
            }
        }
    }
    for (i = 0; i < 5; i++) {
        /* 6 animations for each button. */
        for (j = 0; j < 6; j++) {
            s32 index = j + i * 6;
            void *anm = operator_new(0x28, 1);

            if (anm != NULL) {
                anm = Anm_ctorName(anm, self->res, self->model[i], sAnmKind[j], sAnmName[j], 1);
            }
            self->anm[0][index] = (Anm *) anm;
        }
    }
    {
        /* The two button help pictures. */
        void *hintTexture = G3dResource_GetResTexByName(self->res, "main01_08");

        for (i = 0; i < 2; i++) {
            void *model = operator_new(0x34, 1);
            ResNode node;

            if (model != NULL) {
                model = Model_ctorResByName(model, self->res, "Btn3A");
            }
            self->hintModel[i] = model;
            Model_BindTexture(self->hintModel[i], &texture);
            Model_BindTexture(self->hintModel[i], &hintTexture);
            Model_ClearOutlineIds(self->hintModel[i]);
            model = operator_new(0x34, 1);
            if (model != NULL) {
                model = Model_ctorResByName(model, self->res, "z3000");
            }
            self->hintPosModel[i] = model;
            node = NULL;
            if (Model_FindNode(self->hintPosModel[i], sHintNodeName[i], &node)) {
                ResNode_GetTranslate(&node, &self->hintPos[i]);
                if (isWide) {
                    self->hintPos[i].x = self->widthScale * (self->hintPos[i].x - 320.0f) + 320.0f;
                }
            }
        }
    }
    for (i = 0; i < 6; i++) {
        /* The 6 help pictures. */
        void *helpTexture = G3dResource_GetResTexByName(self->res, sHelpTextureName[i]);
        void *model = operator_new(0x34, 1);
        ResNode node;

        if (model != NULL) {
            model = Model_ctorResByName(model, self->res, sHelpModelName[i]);
        }
        self->helpModel[i] = model;
        Model_BindTexture(self->helpModel[i], &helpTexture);
        Model_ClearOutlineIds(self->helpModel[i]);
        model = operator_new(0x34, 1);
        if (model != NULL) {
            model = Model_ctorResByName(model, self->res, "z3000");
        }
        self->helpPosModel[i] = model;
        node = NULL;
        if (Model_FindNode(self->helpPosModel[i], "Model12", &node)) {
            ResNode_GetTranslate(&node, &self->helpPos[i]);
        }
        if (isWide) {
            self->helpPos[i].x = self->widthScale * (self->helpPos[i].x - 320.0f) + 320.0f;
        }
    }
    for (i = 0; i < 6; i++) {
        /* 2 animations for each help picture. */
        for (j = 0; j < 2; j++) {
            s32 index = j + i * 2;
            void *anm = operator_new(0x28, 1);

            if (anm != NULL) {
                anm = Anm_ctorName(anm, self->res, self->helpModel[i], sHelpAnmKind[j], sHelpAnmName[j], 1);
            }
            self->helpAnm[0][index] = (Anm *) anm;
        }
    }
    /* Object that draws the button help. */
    guide = operator_new(0x2C, 1);
    if (guide != NULL) {
        guide = CButtonGuide_ctor(guide, 0, menuData);
    }
    self->guide = (CButtonGuide *) guide;
    CButtonGuide_SetPos(self->guide, &self->hintPos[0]);
    CButtonGuide_SetWide(self->guide, g_graphics->isWide);
}
