/* game/menu/menu_yes_no_window__800E72D8.c: CYesNoWindow_Create. Belongs to game/menu/menu_yes_no_window.c, kept apart because its declarations differ from its neighbours'. */
/* 800E72D8 size 0x5F8 proven: models e5001, e9200, panes, two buttons */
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
typedef struct ModelPart {
    /* 0x0 */ void *model;
    /* 0x4 */ Vec3f *pos;
} ModelPart;

typedef struct YesNoWindow {
    /* 0x00 */ ModelPart parts[3];
    /* 0x18 */ ViewPart buttons[2];
    /* 0x38 */ CTextPaneSet *panes;
    /* 0x3C */ const char *texts[8]; /* yes, no, caption, line 1, line 2, not used, ok, message */
    /* 0x5C */ const char *defaultTexts[8];
    /* 0x7C */ CTextPane *textPanes[8];
    /* 0x9C */ u8 showParts[2];
    /* 0x9E */ u8 aligns[8];
    /* 0xA6 */ u8 type;  /* 0 yes/no, 1 one button */
    /* 0xA7 */ u8 cursor;
    /* 0xA8 */ void *res;
    /* 0xAC */ Vec3f scale;
    /* 0xB8 */ CButtonGuide *guideYesNo;
    /* 0xBC */ CButtonGuide *guideOk;
} YesNoWindow;

typedef struct PartInfo {
    /* 0x0 */ const char *modelName;
    /* 0x4 */ const char *texName;
    /* 0x8 */ u8 pane;
    /* 0x9 */ u8 animCount;
} PartInfo; /* size 0xC */

void CYesNoWindow_SetCursor(YesNoWindow *self, u8 cursor, s32 playNow);

static const char sModel1[] = "Model1";
static const char sModel4[] = "Model4";
static const char sModel5[] = "Model5";
static const char sModel2[] = "Model2";
static const char sModel3[] = "Model3";
static const char sBtnHelp[] = "BtnHelp";
static const char sM61[] = "m61";
static const char sEm21[] = "e_m21";
static const char sM45[] = "m45";
static const char sM3201[] = "m32_01";
static const char sM3202[] = "m32_02";
static const char sM3203[] = "m32_03";

static inline void *G3dResource_new(void *menuData) {
    void *res = operator_new(4, 1);

    if (res != NULL) {
        res = G3dResource_ctor(res, MenuData_GetFile(menuData, 0));
    }
    return res;
}

/* Builds the window with two buttons (Yes and No) or one OK button: text panes from the layouts "e5001" and
 * "e9200", two button guides, the window parts, both buttons with six animations each, and the standard texts. */
void CYesNoWindow_Create(YesNoWindow *self) {
    void *layoutModels[1];
    void *messageLayouts[1];
    void *node;
    void *texture;
    void *guide;
    s32 i, j;

    self->cursor = 0;
    self->res = NULL;
    memset(self->textPanes, 0, sizeof(self->textPanes));
    memset(self->showParts, 0, sizeof(self->showParts));
    memset(self->aligns, 0, sizeof(self->aligns));
    self->res = G3dResource_new(gMenuData);
    layoutModels[0] = operator_new(0x34, 1);
    if (layoutModels[0] != NULL) {
        layoutModels[0] = Model_ctorResByName(layoutModels[0], self->res, "e5001");
    }
    messageLayouts[0] = operator_new(0x34, 1);
    if (messageLayouts[0] != NULL) {
        messageLayouts[0] = Model_ctorResByName(messageLayouts[0], self->res, "e9200");
    }
    node = NULL;
    /* seven sets of text panes; the last one (place of the OK button) comes from the second layout */
    self->panes = __construct_new_array(operator_new_array(7 * sizeof(CTextPaneSet) + 0x10, 1), CTextPaneSet_ctor, CTextPaneSet_dtor, sizeof(CTextPaneSet), 7);
    memset(self->panes, 0, 7 * sizeof(CTextPaneSet));
    {
        char name[0x20];
        const char *names[7] = {sModel1, sModel4, sModel5, sModel2, sModel3, sBtnHelp, sModel2};

        for (i = 0; i < 7; i++) {
            memset(name, 0, sizeof(name));
            memcpy(name, names[i], sizeof(name));
            if (i == 6) {
                Model_FindNode(messageLayouts[0], name, &node);
            } else {
                Model_FindNode(layoutModels[0], name, &node);
            }
            CTextPaneSet_CreateFromNode(&self->panes[i], &node);
        }
    }
    if (layoutModels[0] != NULL) {
        Model_dtor(layoutModels[0], 1);
    }
    if (messageLayouts[0] != NULL) {
        Model_dtor(messageLayouts[0], 1);
    }
    self->guideYesNo = NULL;
    guide = operator_new(0x2C, 1);
    if (guide != NULL) {
        /* button guide for the Yes/No window */
        guide = CButtonGuide_ctor(guide, 0, gMenuData);
    }
    self->guideYesNo = guide;
    CButtonGuide_SetPos(self->guideYesNo, &self->panes[5].pos);
    CButtonGuide_SetWide(self->guideYesNo, g_graphics->widescreen);
    self->guideOk = NULL;
    guide = operator_new(0x2C, 1);
    if (guide != NULL) {
        /* button guide for the OK window, at the same place */
        guide = CButtonGuide_ctor(guide, 4, gMenuData);
    }
    self->guideOk = guide;
    CButtonGuide_SetPos(self->guideOk, &self->panes[5].pos);
    CButtonGuide_SetWide(self->guideOk, g_graphics->widescreen);
    texture = NULL;
    {
        static const char sWindowTex[] = "main01_07";
        static const char sButtonTex[] = "main01_06";
        /* part 0 = the window, parts 1 and 2 = plates behind the two text lines */
        PartInfo infos[3] = {{sM61, sWindowTex, 0}, {sEm21, sButtonTex, 1}, {sEm21, sButtonTex, 2}};

        for (i = 0; i < 3; i++) {
            ModelPart *part = &self->parts[i];
            void *model = operator_new(0x34, 1);

            if (model != NULL) {
                model = Model_ctorResByName(model, self->res, infos[i].modelName);
            }
            part->model = model;
            Model_SetZTest(part->model, 1);
            part->pos = &self->panes[infos[i].pane].pos;
            texture = G3dResource_GetResTexByName(self->res, infos[i].texName);
            Model_BindTexture(part->model, &texture);
        }
        {
            /* the two buttons */
            PartInfo infos[2] = {{sM45, sButtonTex, 3, 6}, {sM45, sButtonTex, 4, 6}};
            const char *anmNames[6] = {sM3201, sM3202, sM3203, sM3201, sM3202, sM3203};

            for (i = 0; i < 2; i++) {
                ViewPart *button = &self->buttons[i];
                void *model = operator_new(0x34, 1);

                if (model != NULL) {
                    model = Model_ctorResByName(model, self->res, infos[i].modelName);
                }
                button->model = model;
                Model_SetZTest(button->model, 1);
                button->pos = &self->panes[infos[i].pane].pos;
                texture = G3dResource_GetResTexByName(self->res, infos[i].texName);
                Model_BindTexture(button->model, &texture);
                button->anims = operator_new_array(infos[i].animCount * sizeof(Anm *), 1);
                button->animCount = infos[i].animCount;
                switch (i) {
                    case 0:
                    case 1:
                        for (j = 0; j < button->animCount; j++) {
                            s32 kind = 2;
                            void *anm;

                            /* animations 0 to 2 (chosen, not chosen, pressed) have kind 2; 3 to 5 have the same names but kind 0 */
                            if (j >= 3) {
                                kind = 0;
                            }
                            anm = operator_new(0x28, 1);
                            if (anm != NULL) {
                                anm = Anm_ctorName(anm, self->res, button->model, kind, anmNames[j], 0);
                            }
                            button->anims[j] = anm;
                        }
                        /* start as not chosen */
                        Model_SetAnim(button->model, Anm_GetObj(button->anims[1]));
                        Model_SetAnim(button->model, Anm_GetObj(button->anims[4]));
                        break;
                }
            }
        }
    }
    /* cursor on Yes */
    CYesNoWindow_SetCursor(self, 0, 1);
    {
        /* one entry less than the loop reads */
        TextRef refs[7] = {
            {17, 0, 1208}, {17, 0, 1209}, {17, 0, 1532}, {17, 0, 1529}, {17, 0, 1530}, {17, 0, 1538}, {17, 3, 1201},
        };

        s32 k;
        /* the loop reads eight entries, but the table has only seven */
        for (k = 0; k < 8; k++) {
            self->defaultTexts[k] = self->texts[k] = TextData_GetText(gTextData, refs[k].file, refs[k].group, refs[k].index);
        }
    }
    /* type 0 = Yes and No */
    self->type = 0;
    if (g_graphics->widescreen) {
        self->scale.x = 0.75f;
        self->scale.y = self->scale.z = 1.0f;
    } else {
        self->scale.x = self->scale.y = self->scale.z = 1.0f;
    }
}
#pragma pop
