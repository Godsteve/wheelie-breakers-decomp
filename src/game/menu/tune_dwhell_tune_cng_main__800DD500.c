/* game/menu/tune_dwhell_tune_cng_main__800DD500.c: CDwhellTuneCngView_Create. Belongs to game/menu/tune_dwhell_tune_cng_main.c, kept apart because its declarations differ from its neighbours'. */
/* 800DD500 size 0x660 tested: model e2100 (C2100), parts C_m02L/R, e_m20_01, bike preview | live: in the forced unused screen: afterwards arrows, three gauges, button help and bike exist and are drawn. Its layout model C2100 is no */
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
typedef struct TextRef {
    /* 0x0 */ s32 file;
    /* 0x4 */ s32 group;
    /* 0x8 */ s32 index;
} TextRef; /* size 0xC */
void *CRidePreview_ctor(void *self);
void CRidePreview_Load(void *self);
void CRidePreview_SetViewCount(void *self, s32 count);

typedef struct FramePart {
    /* 0x0 */ void *model;
    /* 0x4 */ Vec3f *pos;
} FramePart;

typedef struct DwhellTuneCngView {
    /* 0x00 */ void *menuData;
    /* 0x04 */ void *unk4;
    /* 0x08 */ FramePart frame[1];
    /* 0x10 */ ViewPart parts[4]; /* arrows, then one gauge per parameter */
    /* 0x50 */ CTextPaneSet *panes;
    /* 0x54 */ const char *paramNames[5];
    /* 0x68 */ const char *bikeNames[18];
    /* 0xB0 */ const char *bikeName;
    /* 0xB4 */ u8 unkB4[0xC];
    /* 0xC0 */ Vec3f scale;
    /* 0xCC */ void *preview;
    /* 0xD0 */ void *res;
    /* 0xD4 */ CButtonGuide *buttonGuide;
} DwhellTuneCngView; /* size 0xD8 */

typedef struct PartInfo {
    /* 0x0 */ const char *modelName;
    /* 0x4 */ const char *texName;
    /* 0x8 */ u8 pane;
    /* 0x9 */ u8 anmKind;
    /* 0xA */ u8 animCount;
} PartInfo; /* size 0xC */

typedef struct FrameInfo {
    /* 0x0 */ const char *modelName;
    /* 0x4 */ const char *texName;
    /* 0x8 */ u8 pane;
} FrameInfo; /* size 0xC */

static const char sBtnHelp[] = "BtnHelp";
static const char sEm15[] = "e_m15";
static const char sCm05[] = "C_m05";
static const char sEm20[] = "e_m20";
static const char sCm02L[] = "C_m02L";
static const char sCm02R[] = "C_m02R";

typedef struct ArrowAnmNames {
    const char *names[2];
} ArrowAnmNames;
typedef struct GaugeAnmNames {
    const char *names[1];
} GaugeAnmNames;

/* Builds the view of the "change Duel Runner" screen from layout "C2100": text panes, button guide, frame,
 * arrows, three value bars, the names of the values and runners, and the 3D preview. */
void CDwhellTuneCngView_Create(DwhellTuneCngView *self) {
    void *res;
    void *layoutModels[1];
    void *guide;
    void *preview;
    s32 x, y, width, height;
    void *node;
    void *texture;
    s32 centerX;
    const char *name;
    s32 i, j;

    /* models are squeezed on a wide screen */
    if (g_graphics->widescreen) {
        self->scale.x = 0.75f;
        self->scale.y = self->scale.z = 1.0f;
    } else {
        self->scale.x = self->scale.y = self->scale.z = 1.0f;
    }
    SceneLayer_GetViewport(SceneManager_GetLayer(g_sceneManager, 0x12), &x, &y, &width, &height);
    centerX = (x + width) / 2;
    res = operator_new(4, 1);
    if (res != NULL) {
        res = G3dResource_ctor(res, MenuData_GetFile(gMenuData, 0));
    }
    self->res = res;
    layoutModels[0] = operator_new(0x34, 1);
    if (layoutModels[0] != NULL) {
        layoutModels[0] = Model_ctorResByName(layoutModels[0], self->res, "C2100");
    }
    node = NULL;
    /* six sets of text panes, each read from one layout node */
    self->panes = __construct_new_array(operator_new_array(6 * sizeof(CTextPaneSet) + 0x10, 1), CTextPaneSet_ctor, CTextPaneSet_dtor, sizeof(CTextPaneSet), 6);
    memset(self->panes, 0, 6 * sizeof(CTextPaneSet));
    {
        char name[0x20];
        static const char sModel210[] = "Model210";
        static const char sModel211[] = "Model211";
        static const char sModel213[] = "Model213";
        static const char sModel214[] = "Model214";
        static const char sModel215[] = "Model215";
        const char *names[6] = {sBtnHelp, sModel210, sModel211, sModel213, sModel214, sModel215};
        s32 i1;

        for (i1 = 0; i1 < 6; i1++) {
            memset(name, 0, sizeof(name));
            memcpy(name, names[i1], sizeof(name));
            Model_FindNode(layoutModels[0], name, &node);
            CTextPaneSet_CreateFromNode(&self->panes[i1], &node);
            {
            /* move the panes towards the middle on a wide screen */
            CTextPaneSet *panes = &self->panes[i1];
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
    /* button guide at the place of the first node */
    guide = operator_new(0x2C, 1);
    if (guide != NULL) {
        guide = CButtonGuide_ctor(guide, 0, gMenuData);
    }
    self->buttonGuide = guide;
    CButtonGuide_SetWide(self->buttonGuide, g_graphics->widescreen);
    CButtonGuide_SetPos(self->buttonGuide, &self->panes[0].pos);
    texture = NULL;
    {
        static const char sMain0106[] = "main01_06";
        /* frame model at pane set 2 */
        FrameInfo infos[1] = {{sEm15, sMain0106, 2}};
        s32 i3;

        for (i3 = 0; i3 < 1; i3++) {
            void *model = operator_new(0x34, 1);

            if (model != NULL) {
                model = Model_ctorResByName(model, self->res, infos[i3].modelName);
            }
            {
                FramePart *part = &self->frame[i3];

                part->model = model;
                part->pos = &self->panes[infos[i3].pane].pos;
                texture = G3dResource_GetResTexByName(self->res, infos[i3].texName);
                Model_BindTexture(part->model, &texture);
            }
        }
        {
        /* part 0 = arrows with two animations, parts 1 to 3 = value bars with one; the numbers are pane set, animation kind and count */
        PartInfo infos[4] = {
            {sCm05, sMain0106, 1, 2, 2}, {sEm20, sMain0106, 3, 0, 1}, {sEm20, sMain0106, 4, 0, 1}, {sEm20, sMain0106, 5, 0, 1},
        };
        static const ArrowAnmNames sArrowAnmNames = {{sCm02L, sCm02R}};
        ArrowAnmNames arrowAnmNames = sArrowAnmNames;
        static const char sEm2001[] = "e_m20_01";
        static const GaugeAnmNames sGaugeAnmNames = {{sEm2001}};
        GaugeAnmNames gaugeAnmNames = sGaugeAnmNames;
        const char **names = NULL;
        s32 i4;

        for (i4 = 0; i4 < 4; i4++) {
            ViewPart *part = &self->parts[i4];
            void *model = operator_new(0x34, 1);

            if (model != NULL) {
                model = Model_ctorResByName(model, self->res, infos[i4].modelName);
            }
            part->model = model;
            part->pos = &self->panes[infos[i4].pane].pos;
            texture = G3dResource_GetResTexByName(self->res, infos[i4].texName);
            Model_BindTexture(part->model, &texture);
            part->anims = operator_new_array(infos[i4].animCount * sizeof(Anm *), 1);
            part->animCount = infos[i4].animCount;
            /* names of the animations for arrows and bars */
            switch (i4) {
                case 0:
                    names = arrowAnmNames.names;
                    break;
                case 1:
                case 2:
                case 3:
                    names = gaugeAnmNames.names;
                    break;
            }
            {

            for (j = 0; j < part->animCount; j++) {
                void *anm;

                name = names[j];
                anm = operator_new(0x28, 1);
                if (anm != NULL) {
                    anm = Anm_ctorName(anm, self->res, part->model, infos[i4].anmKind, name, 1);
                }
                part->anims[j] = anm;
                /* the animations stand still until a frame is set */
                Anm_Stop(part->anims[j]);
                Anm_SetRate(part->anims[j], 0.0f);
            }
            }
        }
        }
    }
    memset(self->paramNames, 0, sizeof(self->paramNames));
    {
        /* names of the values */
        s32 files[5] = {15, 15, 15, 15, -1};
        s32 groups[5] = {0, 0, 0, 0, -1};
        s32 indices[5] = {1291, 1292, 1293, 1294, -1};
        s32 i6;

        for (i6 = 0; i6 < 5; i6++) {
            self->paramNames[i6] = TextData_GetText(gTextData, files[i6], groups[i6], indices[i6]);
        }
    }
    {
        /* names of the Duel Runners; -1 = no fixed name, the name given by the player is used */
        TextRef refs[18] = {
            {-1, -1, -1}, {17, 1, 115}, {17, 1, 116}, {17, 1, 118}, {17, 1, 117}, {17, 1, 121},
            {17, 1, 122}, {17, 1, 123}, {17, 1, 124}, {17, 1, 119}, {17, 1, 120}, {17, 0, 1490},
            {17, 1, 126}, {17, 1, 127}, {17, 1, 128}, {17, 1, 129}, {-1, -1, -1}, {-1, -1, -1},
        };
        s32 i7;

        for (i7 = 0; i7 < 18; i7++) {
            self->bikeNames[i7] = TextData_GetText(gTextData, refs[i7].file, refs[i7].group, refs[i7].index);
        }
    }
    self->bikeName = NULL;
    /* 3D preview with one view */
    preview = operator_new(0x244, 1);
    if (preview != NULL) {
        preview = CRidePreview_ctor(preview);
    }
    self->preview = preview;
    CRidePreview_Load(preview);
    CRidePreview_SetViewCount(self->preview, 1);
}
#pragma pop
