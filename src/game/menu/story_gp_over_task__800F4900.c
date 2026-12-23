/* game/menu/story_gp_over_task__800F4900.c: CGPOverView_Create. Belongs to game/menu/story_gp_over_task.c, kept apart because its declarations differ from its neighbours'. */
/* 800F4900 size 0x40C tested: models from the menu archive: B7200 window and character advice text 24.0.41xx | live: off when the screen opens: menu runs, view Draw is called, but nothing is on the screen */
#include "wb/menu.h"

#pragma cplusplus on
extern "C" {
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
extern const char lbl_803B16B0[4]; /* "ref" */
extern const char lbl_803B1654[4]; /* "ref" */

/* the wrapper class only holds the pointer; its methods check it on every use */
typedef ResNodeData *ResNode;

static inline ResNodeData *ResNode_ref(ResNode *self) {
    if (*self == NULL) {
        Panic__Q24nw4r2dbFPCciPCce(lbl_80267C48, 0x2C, lbl_80267C2C, lbl_803B11B0, lbl_803B16B0);
    }
    return *self;
}

/* the const version in the original: same text, other copies of the strings */
static inline ResNodeData *ResNode_constRef(const ResNode *self) {
    if (*self == NULL) {
        Panic__Q24nw4r2dbFPCciPCce(lbl_80268290, 0x2C, lbl_80268274, lbl_803B11B0, lbl_803B1654);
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
typedef struct Anm {
    /* 0x00 */ u8 unk0[0x20];
    /* 0x20 */ s32 length;
} Anm;

void Anm_Restart(Anm *self);
void *Anm_GetObj(Anm *self);
void Anm_SetFrame(Anm *self, f32 frame);
void *Anm_dtor(Anm *self, s32 flag);
void Model_SetAnim(void *model, void *anmObj);
void *Model_dtor(void *self, s32 flag);
typedef struct GraphicsSystem {
    /* 0x00 */ u8 unk0[0x18];
    /* 0x18 */ u8 widescreen;
} GraphicsSystem;

extern GraphicsSystem *g_graphics;
extern void *g_sceneManager;
extern void *gMenuData;
extern void *gTextData;

void *SceneManager_GetLayer(void *sceneManager, s32 layer);
void SceneLayer_GetViewport(void *layer, s32 *x, s32 *y, s32 *width, s32 *height);
void *operator_new(u32 size, s32 heap);
void *operator_new_array(u32 size, s32 heap);
void operator_delete_array(void *ptr);
void *__construct_new_array(void *block, void *ctor, void *dtor, u32 size, u32 count);
void __destroy_new_array(void *array, void *dtor);
void *MenuData_GetFile(void *menuData, s32 index);
const char *TextData_GetText(void *self, s32 file, s32 group, s32 index);
void *G3dResource_ctor(void *self, void *file);
void *G3dResource_dtor(void *self, s32 flag);
void *G3dResource_GetResTexByName(void *self, const char *name);
void *Model_ctorResByName(void *self, void *res, const char *name);
void Model_BindTexture(void *model, void **texture);
void Model_BindAllTextures(void *model, void *res);
void Model_SetZTest(void *model, s32 enabled);
s32 Model_FindNode(void *model, const char *name, ResNode *node);
void *Anm_ctorName(void *self, void *res, void *model, s32 kind, const char *name, s32 loop);
void Anm_Stop(Anm *self);
void Anm_SetRate(Anm *self, f32 rate);
void *CTextPaneSet_ctor(void *self);
void *CTextPaneSet_dtor(void *self, s32 flag);
void CTextPaneSet_CreateFromNode(CTextPaneSet *self, ResNode *node);
CTextPane *CTextPaneSet_GetPane(CTextPaneSet *self, s32 index);
void *CButtonGuide_ctor(void *self, s32 kind, void *menuData);
void *CButtonGuide_dtor(CButtonGuide *self, s32 flag);
void CButtonGuide_SetPos(CButtonGuide *self, const Vec3f *pos);
void CButtonGuide_SetWide(CButtonGuide *self, s32 wide);
void *memset(void *dst, s32 value, u32 size);
void *memcpy(void *dst, const void *src, u32 size);

/* a model with the text pane that gives its place and its animations */
typedef struct ViewPart {
    /* 0x0 */ void *model;
    /* 0x4 */ Vec3f *pos;
    /* 0x8 */ Anm **anims;
    /* 0xC */ s32 animCount;
} ViewPart; /* size 0x10 */
typedef struct TextRef {
    /* 0x0 */ s32 file;
    /* 0x4 */ s32 group;
    /* 0x8 */ s32 index;
} TextRef; /* size 0xC */
void *Model_ctorFileByName(void *self, void *file, const char *name);
void *Anm_ctorOwnName(void *self, void *file, void *model, s32 kind, const char *name, s32 loop);
void Model_ClearOutlineIds(void *model);
void *CGameOverFile_GetWindowData(void *self);
void *CGameOverFile_GetCharData(void *self);

typedef struct OverView {
    /* 0x00 */ CTextPaneSet *panes;
    /* 0x04 */ void *windowModels[2];
    /* 0x0C */ void *charModel;
    /* 0x10 */ void *layoutModels[3];
    /* 0x1C */ Anm *windowAnm;
    /* 0x20 */ Anm *charAnm;
    /* 0x24 */ Vec3f modelPos[3];
    /* 0x48 */ u8 unk48[0x14];
    /* 0x5C */ s32 visible;
    /* 0x60 */ s32 character;
    /* 0x64 */ const char *texts[33];  /* title, 16 first lines, 16 second lines */
    /* 0xE8 */ f32 widthScale;
} OverView;

/* frame of the face animation for each character */
static s32 sCharFrame[21] = {0, 0, 0, 2, 4, 8, 4, 1, 1, 0, 1, 1, 0, 1, 1, 0, 0, 3, 6, 9, 12};

static const char s_Model0[] = "Model0";
static const char s_Model4[] = "Model4";
static const char s_Model3[] = "Model3";
static const char s_evbg13[] = "evbg13";
static const char s_evm01[] = "evm01";
static const char s_evm_on[] = "evm_on";
static const char s_evc01[] = "evc01";
static const char s_evc02[] = "evc02";
static const char s_evc03[] = "evc03";
static const char s_evc04[] = "evc04";
static const char s_evc05[] = "evc05";
static const char s_evc06[] = "evc06";
static const char s_evc07[] = "evc07";
static const char s_evc08[] = "evc08";
static const char s_evc09[] = "evc09";
static const char s_evc10[] = "evc10";
static const char s_evc11[] = "evc11";
static const char s_evc12[] = "evc12";
static const char s_evc13[] = "evc13";
static const char s_evc14[] = "evc14";
static const char s_evc15[] = "evc15";
static const char s_evc16[] = "evc16";
static const char s_evc17[] = "evc17";
static const char s_evc18[] = "evc18";
static const char s_evc19[] = "evc19";
static const char s_evc20[] = "evc20";
static const char s_evc21[] = "evc21";
static const char s_evc01_f[] = "evc01_f";
static const char s_evc02_f[] = "evc02_f";
static const char s_evc03_f[] = "evc03_f";
static const char s_evc04_f[] = "evc04_f";
static const char s_evc05_f[] = "evc05_f";
static const char s_evc06_f[] = "evc06_f";
static const char s_evc07_f[] = "evc07_f";
static const char s_evc08_f[] = "evc08_f";
static const char s_evc09_f[] = "evc09_f";
static const char s_evc10_f[] = "evc10_f";
static const char s_evc11_f[] = "evc11_f";
static const char s_evc12_f[] = "evc12_f";
static const char s_evc13_f[] = "evc13_f";
static const char s_evc14_f[] = "evc14_f";
static const char s_evc15_f[] = "evc15_f";
static const char s_evc16_f[] = "evc16_f";
static const char s_evc17_f[] = "evc17_f";
static const char s_evc18_f[] = "evc18_f";
static const char s_evc19_f[] = "evc19_f";
static const char s_evc20_f[] = "evc20_f";
static const char s_evc21_f[] = "evc21_f";

static inline Vec3f *GetTranslate(ResNode *self) {
    return &ResNode_ref(self)->translate;
}
/* names of the animations of one part */
typedef struct NameTable1 {
    const char *names[1];
} NameTable1;

typedef struct NameTable2 {
    const char *names[2];
} NameTable2;

/* Loads the window after a lost Grand Prix race: places and text panes from the layout model "B7200", the
 * window pictures, the picture of the chosen character with its face, and all texts. gameOverFile holds the
 * window and character files; menuData is not used, gMenuData is read instead. */
void CGPOverView_Create(OverView *self, void *menuData, void *gameOverFile) {
    void *charData;
    s32 isWide = 0;
    void *file;
    void *model;
    void *anm;
    ResNode node;
    s32 i;

    self->widthScale = 1.0f;
    /* on a wide screen everything is made narrower by 3/4, so it is not stretched */
    if (g_graphics->widescreen != 0) {
        isWide = 1;
        self->widthScale = 0.75f;
    }
    self->visible = 0;
    file = MenuData_GetFile(gMenuData, 0);
    node = NULL;
    /* three sets of text panes; the extra 0x10 bytes hold the header of the array */
    self->panes = (CTextPaneSet *)__construct_new_array(operator_new_array(3 * sizeof(CTextPaneSet) + 0x10, 1), (void *)CTextPaneSet_ctor, (void *)CTextPaneSet_dtor, sizeof(CTextPaneSet), 3);
    memset(self->panes, 0, 3 * sizeof(CTextPaneSet));
    {
        char name[0x20];
        /* places of background, window and character from the layout */
        const char *names[3] = {s_Model0, s_Model4, s_Model3};
        s32 part;

        for (part = 0; part < 3; part++) {
            memset(name, 0, sizeof(name));
            memcpy(name, names[part], sizeof(name));
            model = operator_new(0x34, 1);
            if (model != NULL) {
                model = Model_ctorFileByName(model, file, "B7200");
            }
            self->layoutModels[part] = model;
            if (Model_FindNode(self->layoutModels[part], name, &node)) {
                Vec3f *pos = GetTranslate(&node);

                self->modelPos[part].x = pos->x;
                self->modelPos[part].y = pos->y;
                self->modelPos[part].z = pos->z;
                if (isWide) {
                    /* move towards the middle of the screen (x = 320) */
                    self->modelPos[part].x = self->widthScale * (self->modelPos[part].x - 320.0f) + 320.0f;
                }
            }
            CTextPaneSet_CreateFromNode(&self->panes[part], &node);
        }
    }
    {
        /* background and window with its animation */
        void *data = CGameOverFile_GetWindowData(gameOverFile);
        static const NameTable2 sModelNames = {{s_evbg13, s_evm01}};
        NameTable2 modelNames = sModelNames;
        static const NameTable1 sWindowAnmNames = {{s_evm_on}};
        NameTable1 windowAnmNames = sWindowAnmNames;
        s32 windowNo;

        for (windowNo = 0; windowNo < 2; windowNo++) {
            model = operator_new(0x34, 1);
            if (model != NULL) {
                model = Model_ctorFileByName(model, data, modelNames.names[windowNo]);
            }
            self->windowModels[windowNo] = model;
            Model_ClearOutlineIds(self->windowModels[windowNo]);
        }
        anm = operator_new(0x28, 1);
        if (anm != NULL) {
            anm = Anm_ctorOwnName(anm, data, self->windowModels[1], 2, windowAnmNames.names[0], 1);
        }
        self->windowAnm = (Anm *)anm;
    }
    {
        /* one picture and one animation per character; only the chosen one is made */
        charData = CGameOverFile_GetCharData(gameOverFile);
        const char *names[21] = {s_evc01, s_evc02, s_evc03, s_evc04, s_evc05, s_evc06, s_evc07, s_evc08, s_evc09, s_evc10, s_evc11, s_evc12, s_evc13, s_evc14, s_evc15, s_evc16, s_evc17, s_evc18, s_evc19, s_evc20, s_evc21};
        /* the same list a second time, never used */
        const char *unusedNames[21] = {s_evc01, s_evc02, s_evc03, s_evc04, s_evc05, s_evc06, s_evc07, s_evc08, s_evc09, s_evc10, s_evc11, s_evc12, s_evc13, s_evc14, s_evc15, s_evc16, s_evc17, s_evc18, s_evc19, s_evc20, s_evc21};
        const char *anmNames[21] = {s_evc01_f, s_evc02_f, s_evc03_f, s_evc04_f, s_evc05_f, s_evc06_f, s_evc07_f, s_evc08_f, s_evc09_f, s_evc10_f, s_evc11_f, s_evc12_f, s_evc13_f, s_evc14_f, s_evc15_f, s_evc16_f, s_evc17_f, s_evc18_f, s_evc19_f, s_evc20_f, s_evc21_f};

        model = operator_new(0x34, 1);
        if (model != NULL) {
            model = Model_ctorFileByName(model, charData, names[self->character]);
        }
        self->charModel = model;
        Model_ClearOutlineIds(self->charModel);
        anm = operator_new(0x28, 1);
        if (anm != NULL) {
            anm = Anm_ctorOwnName(anm, charData, self->charModel, 4, anmNames[self->character], 0);
        }
        self->charAnm = (Anm *)anm;
        /* the animation is held at one frame, which picks the look of the character */
        Anm_SetFrame(self->charAnm, sCharFrame[self->character]);
        Anm_Stop(self->charAnm);
        Anm_SetRate(self->charAnm, 0.0f);
    }
    {
        /* text ids (file, group, index): entry 0, then 16 texts of file 1 and 16 of file 24, one of each per character */
        TextRef refs[33] = {
            {17, 0, 1410},
            {1, 0, 100},
            {1, 0, 101},
            {1, 0, 102},
            {1, 0, 106},
            {1, 0, 107},
            {1, 0, 6000},
            {1, 0, 6001},
            {1, 0, 6002},
            {1, 0, 111},
            {1, 0, 6003},
            {1, 0, 6004},
            {1, 0, 103},
            {1, 0, 108},
            {1, 0, 109},
            {1, 0, 104},
            {1, 0, 105},
            {24, 0, 4100},
            {24, 0, 4101},
            {24, 0, 4102},
            {24, 0, 4103},
            {24, 0, 4104},
            {24, 0, 4105},
            {24, 0, 4106},
            {24, 0, 4107},
            {24, 0, 4108},
            {24, 0, 4109},
            {24, 0, 4110},
            {24, 0, 4111},
            {24, 0, 4112},
            {24, 0, 4113},
            {24, 0, 4114},
            {24, 0, 4115},
        };
        s32 textNo;

        for (textNo = 0; textNo < 33; textNo++) {
            self->texts[textNo] = TextData_GetText(gTextData, refs[textNo].file, refs[textNo].group, refs[textNo].index);
        }
    }
}
}
#pragma cplusplus reset
