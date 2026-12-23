/* game/menu/tune_player_edit_task_part6.c  0x8011561C-0x80115BDC. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

void *Anm_dtor(void *arg0, s32 arg1);
s32 *CButtonGuide_dtor(s32 *arg0, s32 arg1);
s32 CNewMark_dtor(CNewMark *self, s32 arg1);
void *CPlayerEditView_ctor(void *arg0, s8 arg1);
void *CPlayerEditView_dtor(void *self, s32 destroy);
s32 *G3dResource_dtor(s32 *arg0, s32 arg1);
void *Model_dtor(void *arg0, s32 arg1);
void __dl__FPv(s32 arg0);

/* 8011561C size 0x8 proven: +f08 flag */
void *CPlayerEditView_ctor(void *arg0, s8 arg1) {
    M2C_FIELD(arg0, s8 *, 0xF08) = arg1;
    return arg0;
}

/* 80115624 size 0x134 proven: frees models, anims, NEW marks */
/* Destructor of the "Character Design" view: frees pictures, animations, resource, button help and NEW marks.
 * Frees the view too if destroy is above 0. */
void *CPlayerEditView_dtor(void *self, s32 destroy) {
    void *entry3;
    void *entry2;
    void *entry;
    void *anim;
    void *layoutModel;
    void *model;
    s32 n3;
    s32 n2;
    s32 n;
    s32 *guide;
    s32 *res;
    CNewMark *newMark;

    if (self != NULL) {
        /* 8 pictures (+0) and their layout models (+20); the pointer moves on by 4 bytes per pass */
        entry = self;
        n = 0;
        do {
            model = M2C_FIELD(entry, void **, 0);
            if (model != NULL) {
                Model_dtor(model, 1);
                M2C_FIELD(entry, void **, 0) = NULL;
            }
            layoutModel = M2C_FIELD(entry, void **, 0x20);
            if (layoutModel != NULL) {
                Model_dtor(layoutModel, 1);
                M2C_FIELD(entry, void **, 0x20) = NULL;
            }
            n += 1;
            entry += 4;
        } while (n < 8);
        /* 10 animations (+40) */
        entry2 = self;
        n2 = 0;
        do {
            anim = M2C_FIELD(entry2, void **, 0x40);
            if (anim != NULL) {
                Anm_dtor(anim, 1);
                M2C_FIELD(entry2, void **, 0x40) = NULL;
            }
            n2 += 1;
            entry2 += 4;
        } while (n2 < 0xA);
        /* resource (+68) and button help (+F0C) */
        res = M2C_FIELD(self, s32 **, 0x68);
        if (res != NULL) {
            G3dResource_dtor(res, 1);
            M2C_FIELD(self, s32 **, 0x68) = NULL;
        }
        guide = M2C_FIELD(self, s32 **, 0xF0C);
        if (guide != NULL) {
            CButtonGuide_dtor(guide, 1);
            M2C_FIELD(self, s32 **, 0xF0C) = NULL;
        }
        /* 4 NEW marks (+F18) */
        entry3 = self;
        n3 = 0;
        do {
            newMark = M2C_FIELD(entry3, CNewMark **, 0xF18);
            if (newMark != NULL) {
                CNewMark_dtor(newMark, 1);
                M2C_FIELD(entry3, CNewMark **, 0xF18) = NULL;
            }
            n3 += 1;
            entry3 += 4;
        } while (n3 < 4);
        if (destroy > 0) {
            __dl__FPv((s32) self);
        }
    }
    return self;
}

/* 80115758 size 0x484 proven: F8100 list window */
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
extern const char lbl_803B1778[4]; /* "ref" */
extern const char lbl_803B177C[4]; /* "ref" */

/* the wrapper class only holds the pointer; its methods check it on every use */
typedef ResNodeData *ResNode;

static inline ResNodeData *ResNode_ref(ResNode *self) {
    if (*self == NULL) {
        Panic__Q24nw4r2dbFPCciPCce(lbl_80267C48, 0x2C, lbl_80267C2C, lbl_803B11B0, lbl_803B1778);
    }
    return *self;
}

/* the const version in the original: same text, other copies of the strings */
static inline ResNodeData *ResNode_constRef(const ResNode *self) {
    if (*self == NULL) {
        Panic__Q24nw4r2dbFPCciPCce(lbl_80268290, 0x2C, lbl_80268274, lbl_803B11B0, lbl_803B177C);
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

typedef struct Anm Anm;
typedef struct Graphics {
    u8 unk0[0x18];
    u8 widescreen; /* 0x18 */
} Graphics;
typedef struct CPlayerEditView {
    void *models[8];            /* 0x00 four rows, the scroll bar and others */
    void *layoutModels[8];      /* 0x20 carry the position of each model as a node */
    Anm *anims[10];             /* 0x40 two per row, then the scroll bar */
    void *res;
    Vec3f modelPos[7];
    Vec3f guidePos;             /* the last node, "BtnHelp" */
    u8 unkCC[8];
    s32 rowState[4];
    s32 row;
    s32 visible;
    Vec3f textPos[100];
    Vec3f textSize[100];
    s32 fontSize[100];
    s32 textAlign[100];
    const char *texts[100];
    s32 top;                    /* first shown item */
    s32 itemCount;
    s32 selected;
    u8 unkF08[4];
    CButtonGuide *guide;
    f32 widthScale;             /* 0.75 in widescreen */
} CPlayerEditView;
static s32 sAnmKind[10] = {2, 2, 2, 2, 2, 2, 2, 2, 0, 0};
static char sAnmName[10][0x40] = {"F_m11of", "F_m11on", "F_m11of", "F_m11on", "F_m11of", "F_m11on", "F_m11of", "F_m11on", "e_m08_01", "e_m09_01"};
static char sModelName[8][0x10] = {"F_m11", "F_m11", "F_m11", "F_m11", "e_m08", "F_m12", "F_m10", "Btn3A"};
static char sNodeName[8][0x10] = {"Model3", "Model4", "Model5", "Model6", "Model7", "Model3", "Model2", "BtnHelp"};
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
void CButtonGuide_SetPos(CButtonGuide *self, const Vec3f *pos);
void CButtonGuide_SetWide(CButtonGuide *self, s32 wide);
void *memset(void *dst, s32 value, u32 size);
void *memcpy(void *dst, const void *src, u32 size);

/* Loads the pictures of the "Character Design" list from the menu file and takes their places from the layout
 * model "F8100": four rows, scroll bar, cursor, counter and button help. menuData holds the file. */
void CPlayerEditView_Create(CPlayerEditView *self, void *menuData) {
    ResNode child;
    s32 isWide = 0;
    s32 i, j;
    void *file;
    void *res;
    void *texture;
    void *guide;

    self->widthScale = 1.0f;
    /* on a wide screen everything is made narrower by 3/4, so it is not stretched */
    if (g_graphics->widescreen != 0) {
        isWide = 1;
        self->widthScale = 0.75f;
    }
    self->visible = 0;
    /* open the common menu file */
    file = MenuData_GetFile(menuData, 0);
    res = operator_new(4, 1);
    if (res != NULL) {
        res = G3dResource_ctor(res, file);
    }
    self->res = res;
    texture = G3dResource_GetResTexByName(res, "main01_06");
    for (i = 0; i < 8; i++) {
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
            model = Model_ctorResByName(model, self->res, "F8100");
        }
        self->layoutModels[i] = model;
        /* take the place of the picture from a node of the layout model */
        node = NULL;
        if (Model_FindNode(self->layoutModels[i], sNodeName[i], &node)) {
            ResNode_GetTranslate(&node, &self->modelPos[i]);
            if (isWide) {
                /* move towards the middle of the screen (x = 320) */
                self->modelPos[i].x = self->widthScale * (self->modelPos[i].x - 320.0f) + 320.0f;
            }
            /* all but the button help have a child node for their text */
            if (i != 7) {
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
                        /* the name of the node holds the font size and the alignment */
                        LayoutText_ParseName(gLayoutText, text, &self->fontSize[i], &self->textAlign[i]);
                        if (isWide) {
                            self->textSize[i].x *= self->widthScale;
                        }
                    }
                }
            }
        }
    }
    {
        /* model each animation belongs to */
        s32 modelIndex[10] = {0, 0, 1, 1, 2, 2, 3, 3, 4, 5};

        /* two animations for each of the four rows (normal, chosen), one for the scroll bar and one for the cursor */
        for (i = 0; i < 10; i++) {
            void *anm = operator_new(0x28, 1);

            if (anm != NULL) {
                anm = Anm_ctorName(anm, self->res, self->models[modelIndex[i]], sAnmKind[i], sAnmName[i], 1);
            }
            self->anims[i] = (Anm *)anm;
        }
    }
    /* button help */
    guide = operator_new(0x2C, 1);
    if (guide != NULL) {
        guide = CButtonGuide_ctor(guide, 0, menuData);
    }
    self->guide = (CButtonGuide *)guide;
    CButtonGuide_SetPos(self->guide, &self->guidePos);
    CButtonGuide_SetWide(self->guide, g_graphics->widescreen);
}
#pragma pop
