/* game/story/menu_profiledataview.c  0x800A77EC-0x800A7FA8. File name and borders are suggestions; see docs/regions/story.md. */
#include "wb/story.h"

void *Anm_dtor(void *arg0, s32 arg1);
s32 *CButtonGuide_dtor(s32 *arg0, s32 arg1);
s32 *G3dResource_dtor(s32 *arg0, s32 arg1);
void *MenuDialogOk_dtor(void *arg0, s32 arg1);
void *MenuDialogYesNo_dtor(void *arg0, s32 arg1);
void *Model_dtor(void *arg0, s32 arg1);
s32 ProfileDataView_ctor(void *arg0, s8 arg1);
void *ProfileDataView_dtor(void *self, s32 freeMemory);
void __dl__FPv(s32 arg0);

/* 800A77EC size 0x8 tested: called right after new; class name invented | live: create or delete once per screen, same address */
s32 ProfileDataView_ctor(void *arg0, s8 arg1) {
    M2C_FIELD(arg0, s8 *, 0x2E4) = arg1;
    return (s32) arg0;
}

/* 800A77F4 size 0x138 tested: frees models, anims and resource file; class name invented | live: create or delete once per screen, same address */
/* Destructor of the profile list page. Deletes models, animations, both dialogs, the resource and the button
 * help; with freeMemory above 0 the object itself too. */
void *ProfileDataView_dtor(void *self, s32 freeMemory) {
    void *anmSlot;
    void *modelSlot;
    void *okDialog;
    void *yesNoDialog;
    void *anm;
    void *layoutModel;
    void *model;
    s32 anmNo;
    s32 modelNo;
    s32 *buttonGuide;
    s32 *resource;

    if (self != NULL) {
        /* 7 models and the 7 models that hold their positions. The pointer moves on by 4 bytes each round. */
        modelSlot = self;
        modelNo = 0;
        do {
            model = M2C_FIELD(modelSlot, void **, 0);
            if (model != NULL) {
                Model_dtor(model, 1);
                M2C_FIELD(modelSlot, void **, 0) = NULL;
            }
            layoutModel = M2C_FIELD(modelSlot, void **, 0x1C);
            if (layoutModel != NULL) {
                Model_dtor(layoutModel, 1);
                M2C_FIELD(modelSlot, void **, 0x1C) = NULL;
            }
            modelNo += 1;
            modelSlot += 4;
        } while (modelNo < 7);
        /* 30 animations, 6 for each of the 5 save slots. */
        anmSlot = self;
        anmNo = 0;
        do {
            anm = M2C_FIELD(anmSlot, void **, 0x38);
            if (anm != NULL) {
                Anm_dtor(anm, 1);
                M2C_FIELD(anmSlot, void **, 0x38) = NULL;
            }
            anmNo += 1;
            anmSlot += 4;
        } while (anmNo < 0x1E);
        yesNoDialog = M2C_FIELD(self, void **, 0x2DC);
        if (yesNoDialog != NULL) {
            MenuDialogYesNo_dtor(yesNoDialog, 1);
            M2C_FIELD(self, void **, 0x2DC) = NULL;
        }
        okDialog = M2C_FIELD(self, void **, 0x2E0);
        if (okDialog != NULL) {
            MenuDialogOk_dtor(okDialog, 1);
            M2C_FIELD(self, void **, 0x2E0) = NULL;
        }
        resource = M2C_FIELD(self, s32 **, 0xB0);
        if (resource != NULL) {
            G3dResource_dtor(resource, 1);
            M2C_FIELD(self, s32 **, 0xB0) = NULL;
        }
        buttonGuide = M2C_FIELD(self, s32 **, 0x368);
        if (buttonGuide != NULL) {
            CButtonGuide_dtor(buttonGuide, 1);
            M2C_FIELD(self, s32 **, 0x368) = NULL;
        }
        if (freeMemory > 0) {
            __dl__FPv((s32) self);
        }
    }
    return self;
}

/* 800A792C size 0x67C tested: loads brres models/anims and layout nodes; class name invented | live: Start off: no list, Load had run */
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
extern const char lbl_803B1310[4]; /* "ref" */
extern const char lbl_803B1314[4]; /* "ref" */

/* the wrapper class only holds the pointer; its methods check it on every use */
typedef ResNodeData *ResNode;

static inline ResNodeData *ResNode_ref(ResNode *self) {
    if (*self == NULL) {
        Panic__Q24nw4r2dbFPCciPCce(lbl_80267C48, 0x2C, lbl_80267C2C, lbl_803B11B0, lbl_803B1310);
    }
    return *self;
}

/* the const version in the original: same text, other copies of the strings */
static inline ResNodeData *ResNode_constRef(const ResNode *self) {
    if (*self == NULL) {
        Panic__Q24nw4r2dbFPCciPCce(lbl_80268290, 0x2C, lbl_80268274, lbl_803B11B0, lbl_803B1314);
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

typedef struct CButtonGuide CButtonGuide;
typedef struct Graphics {
    u8 unk0[0x18];
    u8 isWide; /* 0x18 */
} Graphics;
typedef struct ProfileDataView {
    void *models[7]; /* 0x000 */
    void *layoutModels[7]; /* 0x01C: scene model whose nodes hold the places */
    void *anims[30]; /* 0x038 */
    void *res; /* 0x0B0 */
    StoryVec3 modelPos[7]; /* 0x0B4 */
    u8 unk108[0x24];
    s32 ready; /* 0x12C */
    u8 unk130[0x4];
    StoryVec3 textPos[12]; /* 0x134 */
    StoryVec3 textSize[12]; /* 0x1C4 */
    s32 fontSize[12]; /* 0x254 */
    s32 textAlign[12]; /* 0x284 */
    u8 unk2B4[0x28];
    void *yesNoDialog; /* 0x2DC */
    void *okDialog; /* 0x2E0 */
    u8 unk2E4[0x84];
    CButtonGuide *buttonGuide; /* 0x368 */
    f32 wideScale; /* 0x36C: 0.75 on a wide screen */
    u8 deciding; /* 0x370 */
} ProfileDataView;
static s32 sAnmKind[6] = {2, 0, 2, 0, 2, 0};
static char sAnmName[6][0x40] = {"m32_01", "m32_01", "m32_02", "m32_02", "m32_03", "m32_03"};
static char sModelName[7][0x10] = {"m34", "m34", "m34", "m34", "m34", "m35", "Btn3A"};
static char sNodeName[7][0x10] = {"Model6", "Model7", "Model8", "Model9", "Model10", "Model11", "BtnHelp"};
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
void *MenuDialogYesNo_ctor(void *self);
void MenuDialogYesNo_Load(void *self, void *menuData);
void MenuDialogYesNo_Start(void *self);
void *MenuDialogOk_ctor(void *self);
void MenuDialogOk_Load(void *self, void *menuData);
void MenuDialogOk_Start(void *self);
void *CButtonGuide_ctor(void *self, s32 kind, void *menuData);
void CButtonGuide_SetPos(CButtonGuide *self, const StoryVec3 *pos);
void CButtonGuide_SetWide(CButtonGuide *self, s32 wide);

/* Creates the profile list page: 5 save slot buttons, a panel with details, both dialogs and all animations. On
 * a wide screen all x positions are squeezed to 75% around the middle (320). */
void ProfileDataView_Load(ProfileDataView *self, void *menuData) {
    ResNode first;
    ResNode child;
    s32 isWide;
    s32 i, j;
    void *file;
    void *res;
    void *texture;
    void *guide;
    void *dialog;
    s32 k;

    self->deciding = 0;
    isWide = 0;
    self->wideScale = 1.0f;
    /* Factor for the wide screen. */
    if (g_graphics->isWide != 0) {
        isWide = 1;
        self->wideScale = 0.75f;
    }
    /* The yes/no question and the message with one button. */
    dialog = operator_new(0x134, 0);
    if (dialog != NULL) {
        dialog = MenuDialogYesNo_ctor(dialog);
    }
    self->yesNoDialog = dialog;
    MenuDialogYesNo_Load(self->yesNoDialog, menuData);
    MenuDialogYesNo_Start(self->yesNoDialog);
    dialog = operator_new(0xec, 0);
    if (dialog != NULL) {
        dialog = MenuDialogOk_ctor(dialog);
    }
    self->okDialog = dialog;
    MenuDialogOk_Load(self->okDialog, menuData);
    MenuDialogOk_Start(self->okDialog);
    self->ready = 0;
    file = MenuData_GetFile(menuData, 0);
    res = operator_new(4, 1);
    if (res != NULL) {
        res = G3dResource_ctor(res, file);
    }
    self->res = res;
    texture = G3dResource_GetResTexByName(res, "main01_06");
    /* Models 0 to 4 are the save slots, 5 the panel, 6 only the place of the button help. */
    for (i = 0; i < 7; i++) {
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
            model = Model_ctorResByName(model, self->res, "z2100");
        }
        self->layoutModels[i] = model;
        node = NULL;
        /* The place comes from a node of a separate model. */
        if (Model_FindNode(self->layoutModels[i], sNodeName[i], &node)) {
            ResNode_GetTranslate(&node, &self->modelPos[i]);
            if (isWide) {
                self->modelPos[i].x = self->wideScale * (self->modelPos[i].x - 320.0f) + 320.0f;
            }
            if (i != 6) {
                ResNode_GetChild(&node, &first);
                child = first;
                /* The child node gives place and size of the text; letter size and alignment are written in its name. */
                if (child != NULL) {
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
                /* The panel has 7 text fields; the other 6 are stored as texts 6 to 11. */
                if (i == 5) {
                    for (k = 1; k < 7; k++) {
                        ResNode_GetNext(&child, &child);
                        if (child != NULL) {
                            const char *name = ResNode_GetName(&child);
                            char text[0x40];

                            memset(text, 0, 0x40);
                            memcpy(text, name, 0x40);
                            if (name != NULL) {
                                ResNode_GetTranslate(&child, &self->textPos[k + 5]);
                                ResNode_GetScale(&child, &self->textSize[k + 5]);
                                self->textPos[k + 5].x = self->wideScale * self->textPos[k + 5].x + self->modelPos[5].x;
                                self->textPos[k + 5].z = self->modelPos[5].z + self->textPos[k + 5].z;
                                LayoutText_ParseName(gLayoutText, text, &self->fontSize[k + 5], &self->textAlign[k + 5]);
                                if (isWide) {
                                    self->textSize[k + 5].x *= self->wideScale;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    for (i = 0; i < 5; i++) {
        /* 6 animations for each save slot. */
        for (j = 0; j < 6; j++) {
            s32 index = j + i * 6;
            void *anm = operator_new(0x28, 1);

            if (anm != NULL) {
                anm = Anm_ctorName(anm, self->res, self->models[i], sAnmKind[j], sAnmName[j], 1);
            }
            self->anims[index] = anm;
        }
    }
    /* Object that draws the button help. */
    guide = operator_new(0x2C, 1);
    if (guide != NULL) {
        guide = CButtonGuide_ctor(guide, 15, menuData);
    }
    self->buttonGuide = guide;
    CButtonGuide_SetPos(self->buttonGuide, &self->modelPos[6]);
    CButtonGuide_SetWide(self->buttonGuide, g_graphics->isWide);
}
#pragma pop
