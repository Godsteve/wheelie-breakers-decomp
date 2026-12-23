/* game/menu/system_error_window.c  0x8011CBD8-0x8011CE40. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

void CErrorWindow_ctor(void);

/* 8011CBD8 size 0x4 proven: empty */
void CErrorWindow_ctor(void) {

}

/* 8011CBDC size 0x264 proven: z_er02 window, m32_02 buttons */
#pragma push
#pragma use_lmw_stmw off
#pragma dont_inline off
#pragma inline_depth(8)
#pragma always_inline on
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
extern const char lbl_803B1828[4]; /* "ref" */
extern const char lbl_803B1824[4]; /* "ref" */

/* the wrapper class only holds the pointer; its methods check it on every use */
typedef ResNodeData *ResNode;

static inline ResNodeData *ResNode_ref(ResNode *self) {
    if (*self == NULL) {
        Panic__Q24nw4r2dbFPCciPCce(lbl_80267C48, 0x2C, lbl_80267C2C, lbl_803B11B0, lbl_803B1828);
    }
    return *self;
}

static inline void ResNode_GetTranslate(ResNode *self, Vec3f *out) {
    ResNodeData *data = ResNode_ref(self);

    out->x = data->translate.x;
    out->y = data->translate.y;
    out->z = data->translate.z;
}

typedef struct AnmSet AnmSet;

typedef struct ErrorWindow {
    void *models[5];            /* 0x00 button 1, button 2, window, two help pictures */
    AnmSet *anmSets[6];         /* 0x14 chosen, normal and decided, for each of the two buttons */
    void *layoutModel;          /* 0x2C */
    CTextPaneSet *panes[4];     /* 0x30 */
    Vec3f pos[5];               /* 0x40 */
    Vec3f scale;                /* 0x7C x is 0.75 in widescreen */
    s32 buttonCount;            /* 0x88 */
    const char *message;        /* 0x8C */
    const char *buttonTexts[2]; /* 0x90 */
    s32 cursor;                 /* 0x98 */
    s32 state;                  /* 0x9C 0 choose, 1 decided */
} ErrorWindow;

typedef struct Graphics {
    u8 unk0[0x18];
    u8 isWide;
} Graphics;

extern Graphics *g_graphics;
void *operator_new(u32 size, s32 heap);
void *Model_ctorFileByName(void *self, void *file, const char *name);
void Model_SetZTest(void *self, s32 enabled);
s32 Model_FindNode(void *self, const char *name, ResNode *node);
AnmSet *AnmSet_ctorName(AnmSet *self, void *file, void *model, const char *name, s32 loop);
void AnmSet_Attach(AnmSet *self, void *model);
CTextPaneSet *CTextPaneSet_ctor(CTextPaneSet *self);
void CTextPaneSet_CreateFromNode(CTextPaneSet *self, ResNode *node);
CTextPane *CTextPaneSet_GetPane(CTextPaneSet *self, s32 index);

static char s_modelNames[][0x20] = {"z_er02", "z_er02", "z_er01", "z_btn1B", "z_btn2A"};
static char s_anmNames[][0x20] = {"m32_01", "m32_02", "m32_03", "m32_01", "m32_02", "m32_03"};
static char s_layoutName[0x20] = "z5000";
static char s_nodeNames[][0x20] = {"Model1", "Model2", "Model3", "Model4", "BtnHelp"};

/* Builds the error window with its message and up to two buttons, from the models in file. The place of every
 * part and text comes from the nodes of a layout model. Button 1 starts as the chosen one. */
void CErrorWindow_Create(ErrorWindow *self, void *file) {
    /* widescreen: 3/4 as wide */
    if (g_graphics->isWide) {
        Vec3f scale;

        scale.x = 0.75f;
        scale.y = 1.0f;
        scale.z = 1.0f;
        self->scale.x = scale.x;
        self->scale.y = scale.y;
        self->scale.z = scale.z;
    } else {
        Vec3f scale;

        scale.x = 1.0f;
        scale.y = 1.0f;
        scale.z = 1.0f;
        self->scale.x = scale.x;
        self->scale.y = scale.y;
        self->scale.z = scale.z;
    }
    for (s32 i = 0; i < 5; i++) {
        void *model = operator_new(0x34, 1);

        if (model != NULL) {
            model = Model_ctorFileByName(model, file, s_modelNames[i]);
        }
        self->models[i] = model;
        Model_SetZTest(self->models[i], 1);
    }
    for (s32 i = 0; i < 6; i++) {
        /* three animations for each button: chosen, normal and decided */
        s32 button = i / 3;
        AnmSet *anmSet = (AnmSet *)operator_new(0x28, 1);

        if (anmSet != NULL) {
            anmSet = AnmSet_ctorName(anmSet, file, self->models[button], s_anmNames[i], 0);
        }
        self->anmSets[i] = anmSet;
    }
    void *layoutModel = operator_new(0x34, 1);
    if (layoutModel != NULL) {
        layoutModel = Model_ctorFileByName(layoutModel, file, s_layoutName);
    }
    self->layoutModel = layoutModel;
    for (s32 i = 0; i < 5; i++) {
        ResNode node = NULL;

        if (Model_FindNode(self->layoutModel, s_nodeNames[i], &node)) {
            ResNode_GetTranslate(&node, &self->pos[i]);
            /* the first four nodes also hold a text: message, two buttons, and one single button */
            if (i < 4) {
                CTextPaneSet *panes = (CTextPaneSet *)operator_new(0x14, 1);

                if (panes != NULL) {
                    panes = CTextPaneSet_ctor(panes);
                }
                self->panes[i] = panes;
                CTextPaneSet_CreateFromNode(self->panes[i], &node);
                CTextPaneSet_GetPane(self->panes[i], 0);
            }
        }
    }
    self->state = 0;
    self->buttonCount = 2;
    /* button 1 looks chosen, button 2 normal */
    AnmSet_Attach(self->anmSets[0], self->models[0]);
    AnmSet_Attach(self->anmSets[4], self->models[1]);
    self->cursor = 0;
    self->message = NULL;
    self->buttonTexts[0] = NULL;
    self->buttonTexts[1] = NULL;
}
}
#pragma cplusplus reset
#pragma pop
