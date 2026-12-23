/* game/story/menu_menudialogyesno.c  0x800AAA34-0x800AAFD0. File name and borders are suggestions; see docs/regions/story.md. */
#include "wb/story.h"

void *Anm_dtor(void *arg0, s32 arg1);
s32 *CButtonGuide_dtor(s32 *arg0, s32 arg1);
s32 *G3dResource_dtor(s32 *arg0, s32 arg1);
void MenuDialogYesNo_ctor(void);
void *MenuDialogYesNo_dtor(void *self, s32 flag);
void *Model_dtor(void *arg0, s32 arg1);
void __dl__FPv(s32 arg0);

/* 800AAA34 size 0x4 likely: called right after new; class name invented | live: ran only where expected */
void MenuDialogYesNo_ctor(void) {

}

/* 800AAA38 size 0x100 tested: frees models, anims and resource file; class name invented | live: deleted once with its owner, same address */
/* Destructor of the yes/no dialog. Frees everything the object owns; the memory of the object itself is freed
 * only when the flag is above 0. */
void *MenuDialogYesNo_dtor(void *self, s32 flag) {
    void *animSlot;
    void *modelSlot;
    void *anim;
    void *layoutModel;
    void *model;
    s32 j;
    s32 i;
    s32 *guide;
    s32 *resource;

    if (self != NULL) {
        /* Free 4 models at +0 and models that only gave the layout at +10. */
        modelSlot = self;
        i = 0;
        do {
            model = M2C_FIELD(modelSlot, void **, 0);
            if (model != NULL) {
                Model_dtor(model, 1);
                M2C_FIELD(modelSlot, void **, 0) = NULL;
            }
            layoutModel = M2C_FIELD(modelSlot, void **, 0x10);
            if (layoutModel != NULL) {
                Model_dtor(layoutModel, 1);
                M2C_FIELD(modelSlot, void **, 0x10) = NULL;
            }
            i += 1;
            modelSlot += 4;
        } while (i < 4);
        /* Free 12 animations at +20. */
        animSlot = self;
        j = 0;
        do {
            anim = M2C_FIELD(animSlot, void **, 0x20);
            if (anim != NULL) {
                Anm_dtor(anim, 1);
                M2C_FIELD(animSlot, void **, 0x20) = NULL;
            }
            j += 1;
            animSlot += 4;
        } while (j < 0xC);
        /* Then the layout file at +50, the button guide at +12C. */
        resource = M2C_FIELD(self, s32 **, 0x50);
        if (resource != NULL) {
            G3dResource_dtor(resource, 1);
            M2C_FIELD(self, s32 **, 0x50) = NULL;
        }
        guide = M2C_FIELD(self, s32 **, 0x12C);
        if (guide != NULL) {
            CButtonGuide_dtor(guide, 1);
            M2C_FIELD(self, s32 **, 0x12C) = NULL;
        }
        if (flag > 0) {
            __dl__FPv((s32) self);
        }
    }
    return self;
}

/* 800AAB38 size 0x498 tested: loads brres models/anims and layout nodes; class name invented | live: Start off: the dialog is not visible although Load ran */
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
extern const char lbl_803B1368[4]; /* "ref" */
extern const char lbl_803B136C[4]; /* "ref" */

/* the wrapper class only holds the pointer; its methods check it on every use */
typedef ResNodeData *ResNode;

static inline ResNodeData *ResNode_ref(ResNode *self) {
    if (*self == NULL) {
        Panic__Q24nw4r2dbFPCciPCce(lbl_80267C48, 0x2C, lbl_80267C2C, lbl_803B11B0, lbl_803B1368);
    }
    return *self;
}

/* the const version in the original: same text, other copies of the strings */
static inline ResNodeData *ResNode_constRef(const ResNode *self) {
    if (*self == NULL) {
        Panic__Q24nw4r2dbFPCciPCce(lbl_80268290, 0x2C, lbl_80268274, lbl_803B11B0, lbl_803B136C);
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
typedef struct MenuDialogYesNo {
    void *models[4]; /* 0x000 */
    void *layoutModels[4]; /* 0x010: scene model whose nodes hold the places */
    void *anims[12]; /* 0x020 */
    void *res; /* 0x050 */
    StoryVec3 modelPos[4]; /* 0x054 */
    u8 unk84[0x14];
    s32 ready; /* 0x098 */
    StoryVec3 textPos[4]; /* 0x09C */
    StoryVec3 textSize[4]; /* 0x0CC */
    s32 fontSize[4]; /* 0x0FC */
    s32 textAlign[4]; /* 0x10C */
    u8 unk11C[0x10];
    CButtonGuide *buttonGuide; /* 0x12C */
    f32 wideScale; /* 0x130: 0.75 on a wide screen */
} MenuDialogYesNo;
static s32 sAnmKind[6] = {2, 0, 2, 0, 2, 0};
static char sAnmName[6][0x40] = {"m32_01", "m32_01", "m32_02", "m32_02", "m32_03", "m32_03"};
static char sModelName[4][0x10] = {"m45", "m45", "m44", "Btn3A"};
static char sNodeName[4][0x10] = {"Model3", "Model4", "Model5", "BtnHelp"};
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
void Model_SetZTest(void *model, s32 enabled);
void *CButtonGuide_ctor(void *self, s32 kind, void *menuData);
void CButtonGuide_SetPos(CButtonGuide *self, const StoryVec3 *pos);
void CButtonGuide_SetWide(CButtonGuide *self, s32 wide);

/* Builds the yes/no dialog from the menu layout file: two buttons, the message window and the button help,
 * together with the places of their texts and the button animations. */
void MenuDialogYesNo_Load(MenuDialogYesNo *self, void *menuData) {
    ResNode child;
    s32 isWide = 0;
    s32 i, j;
    void *file;
    void *res;
    void *texture;
    void *guide;
    /* Counts the texts found so far. */
    s32 count = 0;

    self->wideScale = 1.0f;
    if (g_graphics->isWide != 0) {
        isWide = 1;
        /* On a 16:9 picture everything is narrowed to 75 percent. */
        self->wideScale = 0.75f;
    }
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
    for (i = 0; i < 4; i++) {
        /* The model that is drawn. */
        void *model = operator_new(0x34, 1);
        ResNode node;

        if (model != NULL) {
            model = Model_ctorResByName(model, self->res, sModelName[i]);
        }
        self->models[i] = model;
        Model_BindTexture(self->models[i], &texture);
        Model_SetZTest(self->models[i], 1);
        Model_ClearOutlineIds(self->models[i]);
        model = operator_new(0x34, 1);
        if (model != NULL) {
            model = Model_ctorResByName(model, self->res, "z1100");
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
            /* The button help has no text. */
            if (i != 3) {
                /* The child node describes the text: place, size (its scale) and, in its name, font size and alignment. */
                ResNode_GetChild(&node, &child);
                if (child != NULL) {
                    const char *name = ResNode_GetName(&child);
                    char text[0x40];

                    memset(text, 0, 0x40);
                    memcpy(text, name, 0x40);
                    if (name != NULL) {
                        ResNode_GetTranslate(&child, &self->textPos[count]);
                        ResNode_GetScale(&child, &self->textSize[count]);
                        self->textPos[count].x = self->wideScale * self->textPos[count].x + self->modelPos[i].x;
                        self->textPos[count].z = self->modelPos[i].z + self->textPos[count].z;
                        /* The height of the node becomes the depth of the text. */
                        self->textPos[count].y = (self->modelPos[i].y + self->textPos[count].y - 20.0f) / 50.0f;
                        LayoutText_ParseName(gLayoutText, text, &self->fontSize[count], &self->textAlign[count]);
                        if (isWide) {
                            self->textSize[count].x *= self->wideScale;
                        }
                        count++;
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
            self->anims[index] = anm;
        }
    }
    /* The button guide is placed where node 3 is. */
    guide = operator_new(0x2C, 1);
    if (guide != NULL) {
        guide = CButtonGuide_ctor(guide, 0, menuData);
    }
    self->buttonGuide = guide;
    CButtonGuide_SetPos(self->buttonGuide, &self->modelPos[3]);
    CButtonGuide_SetWide(self->buttonGuide, g_graphics->isWide);
}
#pragma pop
