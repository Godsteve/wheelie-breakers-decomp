/* game/story/menu_menubaseview.c  0x800AB6A0-0x800ABB60. File name and borders are suggestions; see docs/regions/story.md. */
#include "wb/story.h"

void *Anm_dtor(void *arg0, s32 arg1);
s32 *G3dResource_dtor(s32 *arg0, s32 arg1);
void MenuBaseView_Start(void);
void *MenuBaseView_dtor(void *self, s32 flag);
void *Model_dtor(void *arg0, s32 arg1);
void __dl__FPv(s32 arg0);

/* 800AB6A0 size 0x30 tested: called right after new; title bar and scrolling help; class name invented | live: deleted at race start, created again on leaving, same address */
typedef struct MenuBaseViewWork {
    u8 unk0[0xB0];
    void *title;   /* 0xB0 */
    void *help;    /* 0xB4 */
    u8 unkB8[4];
    u8 visible;    /* 0xBC */
    u8 scrolling;  /* 0xBD */
    u8 unkBE;      /* 0xBE */
    u8 unkBF;
    f32 textX;     /* 0xC0 */
    f32 textRight; /* 0xC4 */
    s32 waitCount; /* 0xC8 */
} MenuBaseViewWork;

/* Constructor of the menu frame with title bar and help line. Both texts start empty and the help line does not
 * scroll. */
MenuBaseViewWork *MenuBaseView_ctor(MenuBaseViewWork *self) {
    self->visible = 1;
    self->title = NULL;
    self->help = NULL;
    self->scrolling = 0;
    self->unkBE = 0;
    self->textRight = 0.0f;
    self->textX = 0.0f;
    self->waitCount = 0;
    return self;
}

/* 800AB6D0 size 0xE4 tested: frees models, anims and resource file; title bar and scrolling help; class name invented | live: deleted at race start, created again on leaving, same address */
/* Destructor of the menu frame (title bar and help line). Frees everything the object owns; the memory of the
 * object itself is freed only when the flag is above 0. */
void *MenuBaseView_dtor(void *self, s32 flag) {
    void *animSlot;
    void *modelSlot;
    void *anim;
    void *layoutModel;
    void *model;
    s32 j;
    s32 i;
    s32 *resource;

    if (self != NULL) {
        /* Free 3 models at +0 and models that only gave the layout at +C. */
        modelSlot = self;
        i = 0;
        do {
            model = M2C_FIELD(modelSlot, void **, 0);
            if (model != NULL) {
                Model_dtor(model, 1);
                M2C_FIELD(modelSlot, void **, 0) = NULL;
            }
            layoutModel = M2C_FIELD(modelSlot, void **, 0xC);
            if (layoutModel != NULL) {
                Model_dtor(layoutModel, 1);
                M2C_FIELD(modelSlot, void **, 0xC) = NULL;
            }
            i += 1;
            modelSlot += 4;
        } while (i < 3);
        /* Free 2 animations at +9C. */
        animSlot = self;
        j = 0;
        do {
            anim = M2C_FIELD(animSlot, void **, 0x9C);
            if (anim != NULL) {
                Anm_dtor(anim, 1);
                M2C_FIELD(animSlot, void **, 0x9C) = NULL;
            }
            j += 1;
            animSlot += 4;
        } while (j < 2);
        /* Then the layout file at +B8. */
        resource = M2C_FIELD(self, s32 **, 0xB8);
        if (resource != NULL) {
            G3dResource_dtor(resource, 1);
            M2C_FIELD(self, s32 **, 0xB8) = NULL;
        }
        if (flag > 0) {
            __dl__FPv((s32) self);
        }
    }
    return self;
}

/* 800AB7B4 size 0x3A8 tested: loads brres models/anims and layout nodes; title bar and scrolling help; class name invented | live: race left with it off: menu without title, background and help bar */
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
extern const char lbl_803B1380[4]; /* "ref" */
extern const char lbl_803B1384[4]; /* "ref" */

/* the wrapper class only holds the pointer; its methods check it on every use */
typedef ResNodeData *ResNode;

static inline ResNodeData *ResNode_ref(ResNode *self) {
    if (*self == NULL) {
        Panic__Q24nw4r2dbFPCciPCce(lbl_80267C48, 0x2C, lbl_80267C2C, lbl_803B11B0, lbl_803B1380);
    }
    return *self;
}

/* the const version in the original: same text, other copies of the strings */
static inline ResNodeData *ResNode_constRef(const ResNode *self) {
    if (*self == NULL) {
        Panic__Q24nw4r2dbFPCciPCce(lbl_80268290, 0x2C, lbl_80268274, lbl_803B11B0, lbl_803B1384);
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
typedef struct MenuBaseView {
    void *models[3]; /* 0x000 */
    void *layoutModels[3]; /* 0x00C: scene model whose nodes hold the places */
    StoryVec3 modelPos[3]; /* 0x018 */
    StoryVec3 textPos[3]; /* 0x03C */
    StoryVec3 textSize[3]; /* 0x060 */
    u8 unk84[0x18];
    void *anims[2]; /* 0x09C */
    s32 fontSize; /* 0x0A4 */
    s32 textAlign; /* 0x0A8 */
    u8 unkAC[0xC];
    void *res; /* 0x0B8 */
    u8 unkBC[0x10];
    f32 wideScale; /* 0x0CC: 0.75 on a wide screen */
} MenuBaseView;
static char sModelName[3][0x40] = {"x_m01_01", "x_m03", "x_m02"};
static char sAnmName[2][0x40] = {"x_m01_01", "x_m01_01"};
static char sNodeName[3][0x10] = {"BG", "MsgWin", "Title"};
static s32 sAnmKind[2] = {2, 4};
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
void LayoutText_CreateInstance(void);

/* Builds the menu frame from its layout file: three models (background part, help bar and title bar), the
 * places of the title and the help line, and two animations of model 0. */
void MenuBaseView_Load(MenuBaseView *self, void *menuData) {
    ResNode child;
    s32 isWide;
    s32 i;
    void *file;
    void *res;

    /* The helper that reads the names of layout nodes is created here. */
    LayoutText_CreateInstance();
    isWide = 0;
    self->wideScale = 1.0f;
    if (g_graphics->isWide != 0) {
        isWide = 1;
        /* On a 16:9 picture everything is narrowed to 75 percent. */
        self->wideScale = 0.75f;
    }
    /* Open the layout file of the menu. */
    file = MenuData_GetFile(menuData, 1);
    res = operator_new(4, 1);
    if (res != NULL) {
        res = G3dResource_ctor(res, file);
    }
    self->res = res;
    for (i = 0; i < 3; i++) {
        /* The model that is drawn. */
        void *model = operator_new(0x34, 1);
        ResNode node;

        if (model != NULL) {
            model = Model_ctorResByName(model, self->res, sModelName[i]);
        }
        self->models[i] = model;
        Model_ClearOutlineIds(self->models[i]);
        model = operator_new(0x34, 1);
        if (model != NULL) {
            model = Model_ctorResByName(model, self->res, "x0000");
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
            if (child != NULL) {
                const char *name = ResNode_GetName(&child);
                char text[0x40];

                memset(text, 0, 0x40);
                memcpy(text, name, 0x40);
                if (name != NULL) {
                    ResNode_GetTranslate(&child, &self->textPos[i]);
                    ResNode_GetScale(&child, &self->textSize[i]);
                    self->textPos[i].x = self->modelPos[i].x + self->textPos[i].x;
                    self->textPos[i].z = self->modelPos[i].z + self->textPos[i].z;
                    LayoutText_ParseName(gLayoutText, text, &self->fontSize, &self->textAlign);
                    if (isWide) {
                        self->textSize[i].x *= self->wideScale;
                    }
                }
            }
        }
    }
    for (i = 0; i < 2; i++) {
        /* Both animations belong to model 0. */
        void *anm = operator_new(0x28, 1);

        if (anm != NULL) {
            anm = Anm_ctorName(anm, self->res, self->models[0], sAnmKind[i], sAnmName[i], 1);
        }
        self->anims[i] = anm;
    }
}
#pragma pop

/* 800ABB5C size 0x4 likely: binds texts by message id and starts the open anims; title bar and scrolling help; class name invented | live: ran only where expected */
void MenuBaseView_Start(void) {

}
