/* game/menu/save_wii_remote_save__800E0BB0.c: CWiiRemoteSaveView_Create. Belongs to game/menu/save_wii_remote_save.c, kept apart because its declarations differ from its neighbours'. */
/* 800E0BB0 size 0x550 proven: model e4010, node CWiiRemoteSaveTask pane names, e_m35 */
#include "wb/menu.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#pragma use_lmw_stmw off
#pragma pool_strings on
extern "C" {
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
typedef struct RemoteSaveView {
    /* 0x00 */ u8 unk0[8];
    /* 0x08 */ ViewPart parts[6]; /* four slots, progress, cursor */
    /* 0x68 */ ViewPart numbers[4];
    /* 0xA8 */ CTextPaneSet *panes;
    /* 0xAC */ u8 unkAC;
    /* 0xAD */ u8 cursorVisible;
    /* 0xAE */ u8 progressVisible;
    /* 0xAF */ u8 unkAF;
    /* 0xB0 */ Vec3f progressPos;
    /* 0xBC */ u8 unkBC[8];
    /* 0xC4 */ CButtonGuide *buttonGuide;
    /* 0xC8 */ Vec3f scale;
    /* 0xD4 */ void *res;
} RemoteSaveView;
typedef struct PartInfo {
    /* 0x0 */ const char *modelName;
    /* 0x4 */ const char *texName;
    /* 0x8 */ u8 pane;
    /* 0x9 */ u8 anmKind;
    /* 0xA */ u8 animCount;
    /* 0xC */ const char **anmNames;
} PartInfo; /* size 0x10 */

static const char sBtnHelp[] = "BtnHelp";
static const char sModel1[] = "Model1";
static const char sModel2[] = "Model2";
static const char sModel3[] = "Model3";
static const char sModel4[] = "Model4";
static const char sCWR01[] = "C_WR01";
static const char sFm06[] = "F_m06";
static const char sM62[] = "m62";
static const char sEm35[] = "e_m35";

/* names of the animations of one part */
typedef struct NameTable1 {
    const char *names[1];
} NameTable1;

typedef struct NameTable2 {
    const char *names[2];
} NameTable2;

/* Builds the view of the "write to Wii Remote" screen from layout "e4010": text panes, button guide, the
 * pictures of four Wii Remotes, the progress picture, the cursor and four player numbers. */
void CWiiRemoteSaveView_Create(RemoteSaveView *self) {
    void *guide;
    const char *name;

    void *res = operator_new(4, 1);
    if (res != NULL) {
        res = G3dResource_ctor(res, MenuData_GetFile(gMenuData, 0));
    }
    self->res = res;
    void *layoutModels[1];
    layoutModels[0] = operator_new(0x34, 1);
    if (layoutModels[0] != NULL) {
        layoutModels[0] = Model_ctorResByName(layoutModels[0], self->res, "e4010");
    }
    void *node = NULL;
    /* five sets of text panes: button guide and the places of the four Remotes */
    self->panes = (CTextPaneSet *)__construct_new_array(operator_new_array(5 * sizeof(CTextPaneSet) + 0x10, 1), (void *)CTextPaneSet_ctor, (void *)CTextPaneSet_dtor, sizeof(CTextPaneSet), 5);
    memset(self->panes, 0, 5 * sizeof(CTextPaneSet));
    {
        char name[0x20];
        const char *names[5] = {sBtnHelp, sModel1, sModel2, sModel3, sModel4};

        for (s32 i = 0; i < 5; i++) {
            memset(name, 0, sizeof(name));
            memcpy(name, names[i], sizeof(name));
            Model_FindNode(layoutModels[0], name, &node);
            CTextPaneSet_CreateFromNode(&self->panes[i], &node);
        }
    }
    if (layoutModels[0] != NULL) {
        Model_dtor(layoutModels[0], 1);
    }
    void *texture = NULL;
    {
        CTextPaneSet *panes = &self->panes[0];

        /* button guide at the place of the first node */
        guide = operator_new(0x2C, 1);
        if (guide != NULL) {
            guide = CButtonGuide_ctor(guide, 0, gMenuData);
        }
        self->buttonGuide = (CButtonGuide *)guide;
        CButtonGuide_SetPos(self->buttonGuide, &panes->pos);
        CButtonGuide_SetWide(self->buttonGuide, g_graphics->widescreen);
    }
    {
        static const char sCWR01on[] = "C_WR01on";
        static const char sCWR01of[] = "C_WR01of";
        static const NameTable2 sSlotAnmNames = {{sCWR01on, sCWR01of}};
        NameTable2 slotAnmNames = sSlotAnmNames;
        static const char sFm0601[] = "F_m06_01";
        static const NameTable1 sProgressAnmNames = {{sFm0601}};
        NameTable1 progressAnmNames = sProgressAnmNames;
        static const char sEm0901[] = "e_m09_01";
        static const NameTable1 sCursorAnmNames = {{sEm0901}};
        NameTable1 cursorAnmNames = sCursorAnmNames;
        static const char sMain0106[] = "main01_06";
        /* parts 0 to 3 = the Remotes (animations on/off), 4 = progress picture, 5 = cursor; the numbers are pane set, animation kind and count */
        PartInfo infos[6] = {
            {sCWR01, sMain0106, 1, 2, 2, slotAnmNames.names},
            {sCWR01, sMain0106, 2, 2, 2, slotAnmNames.names},
            {sCWR01, sMain0106, 3, 2, 2, slotAnmNames.names},
            {sCWR01, sMain0106, 4, 2, 2, slotAnmNames.names},
            {sFm06, sMain0106, 1, 2, 1, progressAnmNames.names},
            {sM62, sMain0106, 1, 2, 1, cursorAnmNames.names},
        };

        for (s32 i = 0; i < 6; i++) {
            ViewPart *part = &self->parts[i];
            void *model = operator_new(0x34, 1);
            const char **names;

            if (model != NULL) {
                model = Model_ctorResByName(model, self->res, infos[i].modelName);
            }
            part->model = model;
            part->pos = &self->panes[infos[i].pane].pos;
            texture = G3dResource_GetResTexByName(self->res, infos[i].texName);
            Model_BindTexture(part->model, &texture);
            part->anims = (Anm **)operator_new_array(infos[i].animCount * sizeof(Anm *), 1);
            part->animCount = infos[i].animCount;
            names = infos[i].anmNames;
            {

            for (s32 j = 0; j < part->animCount; j++) {
                void *anm;

                name = names[j];
                anm = operator_new(0x28, 1);
                if (anm != NULL) {
                    anm = Anm_ctorName(anm, self->res, part->model, infos[i].anmKind, name, 1);
                }
                part->anims[j] = (Anm *)anm;
                /* the animations stand still until they are started */
                Anm_Stop(part->anims[j]);
                Anm_SetRate(part->anims[j], 0.0f);
            }
            }
        }
        /* only the cursor moves from the start */
        Anm_Restart(self->parts[5].anims[0]);
        {
        static const char sCm3601[] = "c_m36_01";
        static const NameTable1 sNumberAnmNames = {{sCm3601}};
        NameTable1 numberAnmNames = sNumberAnmNames;
        /* the player numbers, one at each Remote */
        PartInfo infos[4] = {
            {sEm35, sMain0106, 1, 2, 1, numberAnmNames.names},
            {sEm35, sMain0106, 2, 2, 1, numberAnmNames.names},
            {sEm35, sMain0106, 3, 2, 1, numberAnmNames.names},
            {sEm35, sMain0106, 4, 2, 1, numberAnmNames.names},
        };

        memset(self->numbers, 0, sizeof(self->numbers));
        for (s32 i = 0; i < 4; i++) {
            ViewPart *part = &self->numbers[i];
            void *model = operator_new(0x34, 1);
            const char **names;

            if (model != NULL) {
                model = Model_ctorResByName(model, self->res, infos[i].modelName);
            }
            part->model = model;
            part->pos = &self->panes[infos[i].pane].pos;
            texture = G3dResource_GetResTexByName(self->res, infos[i].texName);
            Model_BindTexture(part->model, &texture);
            part->anims = (Anm **)operator_new_array(infos[i].animCount * sizeof(Anm *), 1);
            part->animCount = infos[i].animCount;
            names = infos[i].anmNames;
            {

            for (s32 j = 0; j < part->animCount; j++) {
                void *anm;

                name = names[j];
                anm = operator_new(0x28, 1);
                if (anm != NULL) {
                    anm = Anm_ctorName(anm, self->res, part->model, infos[i].anmKind, name, 1);
                }
                part->anims[j] = (Anm *)anm;
                Anm_Stop(part->anims[j]);
                Anm_SetRate(part->anims[j], 0.0f);
            }
            }
        }
    }
    }
    /* models are squeezed on a wide screen */
    if (g_graphics->widescreen) {
        self->scale.x = 0.75f;
        self->scale.y = self->scale.z = 1.0f;
    } else {
        self->scale.x = self->scale.y = self->scale.z = 1.0f;
    }
    /* cursor and progress picture are hidden at first */
    self->cursorVisible = 0;
    self->progressVisible = 0;
    memset(&self->progressPos, 0, sizeof(Vec3f));
}
}
#pragma cplusplus reset
