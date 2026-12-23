/* game/menu/tune_test_riding__800DE87C.c: CTestRidingView_Create. Belongs to game/menu/tune_test_riding.c, kept apart because its declarations differ from its neighbours'. */
/* 800DE87C size 0x588 tested: model e3000 with arrows and course pictures | live: once from the view ctor before the first Draw; course picture, button and arrows appear */
#include "wb/menu.h"

#pragma push
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#pragma use_lmw_stmw off
#pragma pool_strings on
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
s32 Model_FindNode(void *model, const char *name, void **node);
void *Anm_ctorName(void *self, void *res, void *model, s32 kind, const char *name, s32 loop);
void Anm_Stop(Anm *self);
void Anm_SetRate(Anm *self, f32 rate);
void *CTextPaneSet_ctor(void *self);
void *CTextPaneSet_dtor(void *self, s32 flag);
void CTextPaneSet_CreateFromNode(CTextPaneSet *self, void **node);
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
void *CNewMark_ctor(void *self, void *menuData);
void *CNewMark_dtor(void *self, s32 flag);

typedef struct TestRidingView {
    /* 0x00 */ u8 unk0[8];
    /* 0x08 */ ViewPart parts[2];
    /* 0x28 */ Anm *frameAnm;
    /* 0x2C */ CButtonGuide *buttonGuide;
    /* 0x30 */ CTextPaneSet *panes;
    /* 0x34 */ void *courseModel;
    /* 0x38 */ Vec3f *coursePos;
    /* 0x3C */ u8 unk3C[0xC];
    /* 0x48 */ const char *courseName;
    /* 0x4C */ u8 unk4C[4];
    /* 0x50 */ Vec3f scale;
    /* 0x5C */ void *res;
    /* 0x60 */ void *newMark;
    /* 0x64 */ u8 courseIsNew;
} TestRidingView; /* size 0x68 */

typedef struct CourseModelNames {
    const char *names[13];
} CourseModelNames;

extern CourseModelNames lbl_8026F958;
/* the same steps as CTestRidingView_SetCourse */
static inline void SetCourse(TestRidingView *self, u8 course, u8 isNew) {
    void *model;

    if (self->courseModel != NULL) {
        Model_dtor(self->courseModel, 1);
        self->courseModel = NULL;
    }
    {
        CourseModelNames table = lbl_8026F958;

        model = operator_new(0x34, 1);
        if (model != NULL) {
            model = Model_ctorResByName(model, self->res, table.names[course]);
        }
        self->courseModel = model;
    }
    Model_SetZTest(self->courseModel, 1);
    Model_BindAllTextures(self->courseModel, self->res);
    self->coursePos = &self->panes[2].pos;
    self->courseIsNew = isNew;
}

typedef struct PartInfo {
    /* 0x0 */ const char *modelName;
    /* 0x4 */ const char *texName;
    /* 0x8 */ u8 pane;
    /* 0x9 */ u8 animCount;
} PartInfo; /* size 0xC */

static const char sBtnHelp[] = "BtnHelp";
static const char sCm04[] = "C_m04";
static const char sCm05[] = "C_m05";
static const char sM3201[] = "m32_01";
static const char sM3202[] = "m32_02";
static const char sM3203[] = "m32_03";
static const char sCm02L[] = "C_m02L";
static const char sCm02R[] = "C_m02R";

static inline void *G3dResource_new(void) {
    void *res = operator_new(4, 1);

    if (res != NULL) {
        res = G3dResource_ctor(res, MenuData_GetFile(gMenuData, 0));
    }
    return res;
}

typedef struct ArrowAnmNames {
    const char *names[2];
} ArrowAnmNames;

/* Builds the view of the test ride screen from layout "e3000": text panes, the course button and the arrows
 * with their animations, the picture of the first course, button guide and NEW mark. */
void CTestRidingView_Create(TestRidingView *self) {
    void *layoutModels[1];
    void *mark;
    void *guide;
    s32 x, y, width, height;
    void *node;
    void *texture;
    s32 centerX;
    s32 i, j;

    /* models are squeezed on a wide screen */
    if (g_graphics->widescreen) {
        self->scale.x = 0.75f;
        self->scale.y = self->scale.z = 1.0f;
    } else {
        self->scale.x = self->scale.y = self->scale.z = 1.0f;
    }
    self->res = G3dResource_new();
    self->courseName = NULL;
    self->courseIsNew = 0;
    layoutModels[0] = operator_new(0x34, 1);
    if (layoutModels[0] != NULL) {
        layoutModels[0] = Model_ctorResByName(layoutModels[0], self->res, "e3000");
    }
    SceneLayer_GetViewport(SceneManager_GetLayer(g_sceneManager, 0x12), &x, &y, &width, &height);
    centerX = (x + width) / 2;
    node = NULL;
    /* three sets of text panes, each read from one layout node */
    self->panes = __construct_new_array(operator_new_array(3 * sizeof(CTextPaneSet) + 0x10, 1), CTextPaneSet_ctor, CTextPaneSet_dtor, sizeof(CTextPaneSet), 3);
    memset(self->panes, 0, 3 * sizeof(CTextPaneSet));
    {
        static const char sModel612[] = "Model612";
        static const char sModel617[] = "Model617";
        const char *names[3] = {sBtnHelp, sModel612, sModel617};

        s32 j;

        for (j = 0; j < 3; j++) {
            Model_FindNode(layoutModels[0], names[j], &node);
            CTextPaneSet_CreateFromNode(&self->panes[j], &node);
            {
            /* move the panes towards the middle on a wide screen */
            CTextPaneSet *panes = &self->panes[j];
            u32 k;

            for (k = 0; k < panes->count; k++) {
                CTextPaneSet_GetPane(panes, k)->pos.x = self->scale.x * (CTextPaneSet_GetPane(panes, k)->pos.x - centerX) + centerX;
            }
            }
        }
    }
    if (layoutModels[0] != NULL) {
        Model_dtor(layoutModels[0], 1);
    }
    texture = NULL;
    {
        static const char sMain0106[] = "main01_06";
        /* part 0 = course button with three animations, part 1 = arrows with two */
        PartInfo infos[2] = {{sCm04, sMain0106, 1, 3}, {sCm05, sMain0106, 1, 2}};
        const char *frameAnmNames[3] = {sM3201, sM3202, sM3203};
        static const ArrowAnmNames sArrowAnmNames = {{sCm02L, sCm02R}};
        ArrowAnmNames arrowAnmNames = sArrowAnmNames;

        self->frameAnm = NULL;
        for (i = 0; i < 2; i++) {
            void *model = operator_new(0x34, 1);
            ViewPart *part = &self->parts[i];

            if (model != NULL) {
                model = Model_ctorResByName(model, self->res, infos[i].modelName);
            }
            part->model = model;
            part->pos = &self->panes[infos[i].pane].pos;
            texture = G3dResource_GetResTexByName(self->res, infos[i].texName);
            Model_BindTexture(part->model, &texture);
            part->anims = operator_new_array(infos[i].animCount * sizeof(Anm *), 1);
            part->animCount = infos[i].animCount;
            for (j = 0; j < part->animCount; j++) {
                void *anm;
                const char *name = frameAnmNames[j];

                /* the arrows use their own animation names */
                if (i == 1) {
                    name = arrowAnmNames.names[j];
                }
                anm = operator_new(0x28, 1);
                if (anm != NULL) {
                    anm = Anm_ctorName(anm, self->res, part->model, 2, name, 0);
                }
                part->anims[j] = anm;
                Anm_Restart(part->anims[j]);
            }
            /* the button has one more animation, of another kind */
            if (i == 0) {
                void *anm;
                anm = operator_new(0x28, 1);

                if (anm != NULL) {
                    anm = Anm_ctorName(anm, self->res, part->model, 0, "m32_01", 1);
                }
                self->frameAnm = anm;
                Model_SetAnim(part->model, Anm_GetObj(self->frameAnm));
                Model_SetAnim(part->model, Anm_GetObj(part->anims[0]));
            }
        }
    }
    memset(&self->courseModel, 0, sizeof(self->courseModel) + sizeof(self->coursePos));
    /* picture of course 0, not new */
    SetCourse(self, 0, 0);
    self->buttonGuide = NULL;
    /* button guide and NEW mark */
    guide = operator_new(0x2C, 1);
    if (guide != NULL) {
        guide = CButtonGuide_ctor(guide, 0, gMenuData);
    }
    self->buttonGuide = guide;
    CButtonGuide_SetPos(self->buttonGuide, &self->panes[0].pos);
    CButtonGuide_SetWide(self->buttonGuide, g_graphics->widescreen);
    mark = operator_new(0x34, 1);
    if (mark != NULL) {
        mark = CNewMark_ctor(mark, gMenuData);
    }
    self->newMark = mark;
}
#pragma pop
