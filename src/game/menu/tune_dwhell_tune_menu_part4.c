/* game/menu/tune_dwhell_tune_menu_part4.c  0x800DC8E8-0x800DCC9C. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"


/* 800DC8E8 size 0x3B4 tested: e_m13 buttons with texts | live: first after the ctor on the new object; Init and Release then use the models. The two buttons are never drawn (left-over menu) */
#pragma push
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
extern const char lbl_803B1580[4]; /* "ref" */
extern const char lbl_803B1584[4]; /* "ref" */

/* the wrapper class only holds the pointer; its methods check it on every use */
typedef ResNodeData *ResNode;

static inline ResNodeData *ResNode_ref(ResNode *self) {
    if (*self == NULL) {
        Panic__Q24nw4r2dbFPCciPCce(lbl_80267C48, 0x2C, lbl_80267C2C, lbl_803B11B0, lbl_803B1580);
    }
    return *self;
}

/* the const version in the original: same text, other copies of the strings */
static inline ResNodeData *ResNode_constRef(const ResNode *self) {
    if (*self == NULL) {
        Panic__Q24nw4r2dbFPCciPCce(lbl_80268290, 0x2C, lbl_80268274, lbl_803B11B0, lbl_803B1584);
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
typedef struct DwhellTuneMenuView {
    /* 0x00 */ void *models[3];        /* two buttons, then the button help */
    /* 0x0C */ void *layoutModels[3];  /* carry the position of each model as a node */
    /* 0x18 */ void *anims[2][2];
    /* 0x28 */ void *res;
    /* 0x2C */ Vec3f modelPos[3];
    /* 0x50 */ u8 unk50[8];
    /* 0x58 */ s32 unk58;
    /* 0x5C */ s32 buttonState[2];
    /* 0x64 */ s32 visible;
    /* 0x68 */ Vec3f textPos[4];
    /* 0x98 */ Vec3f textSize[4];
    /* 0xC8 */ s32 fontSize[4];
    /* 0xD8 */ s32 textAlign[4];
    /* 0xE8 */ const char *texts[4];
    /* 0xF8 */ s32 unkF8;
    /* 0xFC */ Vec3f scale;
} DwhellTuneMenuView; /* size 0x108 */

static const char sButtonTex[] = "main01_06";
static const char sHelpTex[] = "main01_08";
static const char *sButtonTexName = sButtonTex;
static const char *sHelpTexName = sHelpTex;
static const char *sLayoutName = "e0000";
static s32 sAnmKind[2] = {2, 2};
static const char sAnmName[2][0x40] = {"m32_01", "m32_02"};
static const char sModelName[3][0x10] = {"e_m13", "e_m13", "Btn3A"};
static const char sNodeName[3][0x10] = {"Model1", "Model2", "BtnHelp"};

/* Builds the view of the Duel Runner tuning menu from its layout archive: two buttons with text and animations,
 * and the help picture (model 2), which has its own texture and no text. */
void CDwhellTuneMenuView_Create(DwhellTuneMenuView *self, void *menuData) {
    ResNode child;
    s32 i, j;
    void *file;
    void *res;
    void *texture;
    void *helpTexture;

    self->visible = 0;
    file = MenuData_GetFile(menuData, 0);
    res = operator_new(4, 1);
    if (res != NULL) {
        res = G3dResource_ctor(res, file);
    }
    self->res = res;
    texture = G3dResource_GetResTexByName(res, sButtonTexName);
    /* two buttons and the help picture */
    for (i = 0; i < 3; i++) {
        void *model = operator_new(0x34, 1);
        ResNode node;

        if (model != NULL) {
            model = Model_ctorResByName(model, self->res, sModelName[i]);
        }
        self->models[i] = model;
        Model_BindTexture(self->models[i], &texture);
        /* the help picture uses its own texture */
        if (i == 2) {
            helpTexture = G3dResource_GetResTexByName(self->res, sHelpTexName);
            Model_BindTexture(self->models[i], &helpTexture);
        }
        Model_ClearOutlineIds(self->models[i]);
        model = operator_new(0x34, 1);
        if (model != NULL) {
            model = Model_ctorResByName(model, self->res, sLayoutName);
        }
        self->layoutModels[i] = model;
        node = NULL;
        /* a layout node gives the position, its child node the text position and size */
        if (Model_FindNode(self->layoutModels[i], sNodeName[i], &node)) {
            ResNode_GetTranslate(&node, &self->modelPos[i]);
            if (i != 2) {
                ResNode_GetChild(&node, &child);
                if (child != NULL) {
                    const char *name = ResNode_GetName(&child);
                    char text[0x40];

                    memset(text, 0, 0x40);
                    memcpy(text, name, 0x40);
                    if (name != NULL) {
                        ResNode_GetTranslate(&child, &self->textPos[i]);
                        ResNode_GetScale(&child, &self->textSize[i]);
                        /* the text position is relative to the button */
                        self->textPos[i].x = self->modelPos[i].x + self->textPos[i].x;
                        self->textPos[i].z = self->modelPos[i].z + self->textPos[i].z;
                        /* font size and alignment are written in the name of the node */
                        LayoutText_ParseName(gLayoutText, text, &self->fontSize[i], &self->textAlign[i]);
                    }
                }
            }
        }
    }
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 2; j++) {
            /* two animations for each button */
            s32 index = j + i * 2;
            void *anm = operator_new(0x28, 1);

            if (anm != NULL) {
                anm = Anm_ctorName(anm, self->res, self->models[i], sAnmKind[j], sAnmName[j], 1);
            }
            (&self->anims[0][0])[index] = anm;
        }
    }
    self->unkF8 = 2;
}
}
#pragma cplusplus reset
#pragma pop
