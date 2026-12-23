/* game/menu/menu_keyboard_window.c  0x800EE5CC-0x800EEBD8. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

void *Anm_dtor(void *arg0, s32 arg1);
s32 *CButtonGuide_dtor(s32 *arg0, s32 arg1);
CKeyboardWindow *CKeyboardWindow_ctor(CKeyboardWindow *self);
void *CKeyboardWindow_dtor(CKeyboardWindow *self, s32 destroy);
s32 *G3dResource_dtor(s32 *arg0, s32 arg1);
void *MenuDialogOk_dtor(void *arg0, s32 arg1);
void *MenuDialogYesNo_dtor(void *arg0, s32 arg1);
void *Model_dtor(void *arg0, s32 arg1);
void __dl__FPv(s32 arg0);

/* 800EE5CC size 0xC proven: sets +15a0 = 1 */
CKeyboardWindow *CKeyboardWindow_ctor(CKeyboardWindow *self) {
    M2C_FIELD(self, s8 *, 0x15A0) = 1;
    return self;
}

/* 800EE5D8 size 0x138 proven: frees 75 key models x2, 146 anims, dialogs */
/* Destructor of the keyboard window: frees 75 key models, 75 text layout models, 146 key animations, the
 * archive, both dialogs and the button guide. destroy > 0 also frees the object itself. */
void *CKeyboardWindow_dtor(CKeyboardWindow *self, s32 destroy) {
    CKeyboardWindow *keyBase;
    CKeyboardWindow *animBase;
    s32 *archive;
    s32 *guide;
    s32 key;
    s32 anim;
    void *keyModel;
    void *textModel;
    void *keyAnim;
    void *yesNoDialog;
    void *okDialog;

    if (self != NULL) {
        /* the lists are read with a pointer that moves 4 bytes in each round */
        keyBase = self;
        key = 0;
        do {
            keyModel = keyBase->keyModels[0];
            if (keyModel != NULL) {
                Model_dtor(keyModel, 1);
                keyBase->keyModels[0] = NULL;
            }
            /* the second list with 75 models follows directly after the first one */
            textModel = keyBase->keyModels[0x4B];
            if (textModel != NULL) {
                Model_dtor(textModel, 1);
                keyBase->keyModels[0x4B] = NULL;
            }
            key += 1;
            keyBase = (CKeyboardWindow *)((s8 *)keyBase + 4);
        } while (key < 0x4B);
        /* two animations for each of 73 keys */
        animBase = self;
        anim = 0;
        do {
            keyAnim = animBase->keyAnims[0];
            if (keyAnim != NULL) {
                Anm_dtor(keyAnim, 1);
                animBase->keyAnims[0] = NULL;
            }
            anim += 1;
            animBase = (CKeyboardWindow *)((s8 *)animBase + 4);
        } while (anim < 0x92);
        /* layout archive */
        archive = M2C_FIELD(self, s32 **, 0x4A0);
        if (archive != NULL) {
            G3dResource_dtor(archive, 1);
            M2C_FIELD(self, s32 **, 0x4A0) = NULL;
        }
        yesNoDialog = self->confirmDialog;
        if (yesNoDialog != NULL) {
            MenuDialogYesNo_dtor(yesNoDialog, 1);
            self->confirmDialog = NULL;
        }
        okDialog = self->messageDialog;
        if (okDialog != NULL) {
            MenuDialogOk_dtor(okDialog, 1);
            self->messageDialog = NULL;
        }
        /* button guide */
        guide = M2C_FIELD(self, s32 **, 0x15A4);
        if (guide != NULL) {
            CButtonGuide_dtor(guide, 1);
            M2C_FIELD(self, s32 **, 0x15A4) = NULL;
        }
        if (destroy > 0) {
            __dl__FPv((s32) self);
        }
    }
    return self;
}

/* 800EE710 size 0x4C8 proven: 75 keys from menu archive main01_06 */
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
extern const char lbl_803B1638[4]; /* "ref" */
extern const char lbl_803B163C[4]; /* "ref" */

/* the wrapper class only holds the pointer; its methods check it on every use */
typedef ResNodeData *ResNode;

static inline ResNodeData *ResNode_ref(ResNode *self) {
    if (*self == NULL) {
        Panic__Q24nw4r2dbFPCciPCce(lbl_80267C48, 0x2C, lbl_80267C2C, lbl_803B11B0, lbl_803B1638);
    }
    return *self;
}

/* the const version in the original: same text, other copies of the strings */
static inline ResNodeData *ResNode_constRef(const ResNode *self) {
    if (*self == NULL) {
        Panic__Q24nw4r2dbFPCciPCce(lbl_80268290, 0x2C, lbl_80268274, lbl_803B11B0, lbl_803B163C);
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
#pragma cplusplus on
extern "C" {
typedef struct GraphicsSystem {
    /* 0x00 */ u8 unk0[0x18];
    /* 0x18 */ u8 widescreen;
} GraphicsSystem;

extern GraphicsSystem *g_graphics;
typedef struct KeyboardWindow {
    /* 0x0000 */ void *keyModels[75];
    /* 0x012C */ void *textModels[75];
    /* 0x0258 */ void *keyAnims[146];  /* two for each key: chosen, not chosen */
    /* 0x04A0 */ void *res;
    /* 0x04A4 */ void *confirmDialog;
    /* 0x04A8 */ void *messageDialog;
    /* 0x04AC */ Vec3f keyPos[75];  /* 74: the button guide */
    /* 0x0830 */ u8 unk830[8];
    /* 0x0838 */ s32 keyState[73];  /* 0: chosen, 1: not chosen */
    /* 0x095C */ s32 cursor;
    /* 0x0960 */ s32 state;
    /* 0x0964 */ s32 page;  /* which set of letters */
    /* 0x0968 */ Vec3f textPos[74];  /* 73: the text line */
    /* 0x0CE0 */ Vec3f textSize[74];
    /* 0x1058 */ s32 fontSize[74];
    /* 0x1180 */ s32 textAlign[74];
    /* 0x12A8 */ const char *texts[74];
    /* 0x13D0 */ u8 unk13D0[0x100];
    /* 0x14D0 */ s32 messageVisible;
    /* 0x14D4 */ char text[0x1F];
    /* 0x14F3 */ char shownText[0x61];  /* text with the cursor mark */
    /* 0x1554 */ s32 textLength;
    /* 0x1558 */ u8 unk1558;
    /* 0x1559 */ u8 confirmOpen;
    /* 0x155A */ u8 messageOpen;
    /* 0x155C */ s32 charWidth[16];  /* 1 or 2 bytes per letter */
    /* 0x159C */ s32 maxLength;
    /* 0x15A0 */ u8 latinOnly;  /* no keys 3 and 4 (kana), own set of signs */
    /* 0x15A4 */ CButtonGuide *buttonGuide;
    /* 0x15A8 */ f32 scaleX;
    /* 0x15AC */ f32 textOffsetY;
    /* 0x15B0 */ u8 unk15B0;
    /* 0x15B4 */ s32 unk15B4;
} KeyboardWindow;
extern void *gLayoutText;

void *operator_new(u32 size, s32 heap);
void *MenuData_GetFile(void *self, s32 index);
void *G3dResource_ctor(void *self, void *file);
void *G3dResource_GetResTexByName(void *self, const char *name);
void *Model_ctorResByName(void *self, void *res, const char *name);
void Model_BindTexture(void *model, void **texture);
void Model_ClearOutlineIds(void *model);
s32 Model_FindNode(void *model, const char *name, ResNode *node);
void *Anm_ctorName(void *self, void *res, void *model, s32 kind, const char *name, s32 loop);
void LayoutText_ParseName(void *self, const char *name, s32 *fontSize, s32 *align);
void *CButtonGuide_ctor(void *self, s32 kind, void *menuData);
void CButtonGuide_SetPos(CButtonGuide *self, const Vec3f *pos);
void CButtonGuide_SetWide(CButtonGuide *self, s32 wide);
void *MenuDialogYesNo_ctor(void *self);
void MenuDialogYesNo_Load(void *self, void *menuData);
void MenuDialogYesNo_Start(void *self);
void *MenuDialogOk_ctor(void *self);
void MenuDialogOk_Load(void *self, void *menuData);
void MenuDialogOk_Start(void *self);
void *memset(void *dst, s32 value, u32 size);
void *memcpy(void *dst, const void *src, u32 size);

static s32 sAnmKind[2] = {2, 2};
static char sAnmName[2][0x40] = {"m32_01", "m32_02"};
static char sKeyModelName[75][0x10] = {
    "H_m05", "H_m06", "H_m06", "H_m07", "H_m07", "H_m07", "H_m07",
    "H_m08", "H_m08", "H_m08", "H_m08", "H_m08", "H_m08", "H_m08", "H_m08", "H_m08", "H_m08", "H_m08",
    "H_m08", "H_m08", "H_m08", "H_m08", "H_m08", "H_m08", "H_m08", "H_m08", "H_m08", "H_m08", "H_m08",
    "H_m08", "H_m08", "H_m08", "H_m08", "H_m08", "H_m08", "H_m08", "H_m08", "H_m08", "H_m08", "H_m08",
    "H_m08", "H_m08", "H_m08", "H_m08", "H_m08", "H_m08", "H_m08", "H_m08", "H_m08", "H_m08", "H_m08",
    "H_m08", "H_m08", "H_m08", "H_m08", "H_m08", "H_m08", "H_m08", "H_m08", "H_m08", "H_m08", "H_m08",
    "H_m08", "H_m08", "H_m08", "H_m08", "H_m08", "H_m08", "H_m08", "H_m08", "H_m08", "H_m08", "H_m08",
    "H_m04", "Btn3A",
};
static char sKeyNodeName[75][0x10] = {
    "Model5", "Model6", "Model7", "Model8", "Model9", "Model10", "Model11", "Model701",
    "Model702", "Model703", "Model704", "Model705", "Model706", "Model707", "Model708", "Model709",
    "Model710", "Model711", "Model712", "Model713", "Model714", "Model715", "Model716", "Model717",
    "Model718", "Model719", "Model720", "Model721", "Model722", "Model723", "Model724", "Model725",
    "Model726", "Model727", "Model728", "Model729", "Model730", "Model731", "Model732", "Model733",
    "Model734", "Model735", "Model736", "Model737", "Model738", "Model739", "Model740", "Model741",
    "Model742", "Model743", "Model744", "Model745", "Model746", "Model747", "Model748", "Model749",
    "Model750", "Model751", "Model752", "Model753", "Model754", "Model755", "Model756", "Model757",
    "Model758", "Model759", "Model760", "Model761", "Model762", "Model763", "Model764", "Model765",
    "Model766", "Model4", "BtnHelp",
};

/* Builds the keyboard window from the common menu archive: 75 key models with the places of their letters, two
 * animations for each key, button guide, yes/no dialog and message window. */
void CKeyboardWindow_Create(KeyboardWindow *self, void *menuData) {
    ResNode child;
    s32 isWide;
    s32 i, j;
    void *file;
    void *res;
    void *texture;
    void *guide;
    void *dialog;

    self->unk15B0 = 0;
    self->scaleX = 1.0f;
    /* on a wide screen everything is squeezed by 0.75 */
    isWide = 0;
    if (g_graphics->widescreen) {
        isWide = 1;
        self->scaleX = 0.75f;
    }
    /* standard length; the screens set their own with SetMaxLength */
    self->maxLength = 6;
    self->state = 0;
    /* first page of letters: 0 Hiragana, 1 Katakana, 2 Latin, 3 signs */
    if (self->latinOnly) {
        self->page = 2;
    } else {
        self->page = 0;
    }
    file = MenuData_GetFile(menuData, 0);
    res = operator_new(4, 1);
    if (res != NULL) {
        res = G3dResource_ctor(res, file);
    }
    self->res = res;
    texture = G3dResource_GetResTexByName(res, "main01_06");
    /* places 0 to 72 are keys, 73 is the text field, 74 only gives the place of the button guide */
    for (i = 0; i < 75; i++) {
        void *model = operator_new(0x34, 1);
        ResNode node;

        if (model != NULL) {
            model = Model_ctorResByName(model, self->res, sKeyModelName[i]);
        }
        self->keyModels[i] = model;
        Model_BindTexture(self->keyModels[i], &texture);
        Model_ClearOutlineIds(self->keyModels[i]);
        model = operator_new(0x34, 1);
        if (model != NULL) {
            model = Model_ctorResByName(model, self->res, "H7000");
        }
        self->textModels[i] = model;
        node = NULL;
        /* a layout node gives the key position, its child node the position and size of the letter */
        if (Model_FindNode(self->textModels[i], sKeyNodeName[i], &node)) {
            ResNode_GetTranslate(&node, &self->keyPos[i]);
            if (isWide) {
                self->keyPos[i].x = self->scaleX * (self->keyPos[i].x - 320.0f) + 320.0f;
            }
            if (i != 74) {
                ResNode_GetChild(&node, &child);
                if (child != NULL) {
                    const char *name = ResNode_GetName(&child);
                    char text[0x40];

                    memset(text, 0, 0x40);
                    memcpy(text, name, 0x40);
                    if (name != NULL) {
                        ResNode_GetTranslate(&child, &self->textPos[i]);
                        ResNode_GetScale(&child, &self->textSize[i]);
                        /* the letter position is relative to the key */
                        self->textPos[i].x = self->scaleX * self->textPos[i].x + self->keyPos[i].x;
                        self->textPos[i].z = self->keyPos[i].z + self->textPos[i].z;
                        /* font size and alignment are written in the name of the node */
                        LayoutText_ParseName(gLayoutText, text, &self->fontSize[i], &self->textAlign[i]);
                        if (isWide) {
                            self->textSize[i].x *= self->scaleX;
                        }
                    }
                }
            }
        }
    }
    /* two animations for each key: 0 chosen, 1 not chosen */
    for (i = 0; i < 73; i++) {
        for (j = 0; j < 2; j++) {
            s32 index = j + i * 2;
            void *anm = operator_new(0x28, 1);

            if (anm != NULL) {
                anm = Anm_ctorName(anm, self->res, self->keyModels[i], sAnmKind[j], sAnmName[j], 1);
            }
            self->keyAnims[index] = anm;
        }
    }
    /* button guide */
    guide = operator_new(0x2C, 1);
    if (guide != NULL) {
        guide = CButtonGuide_ctor(guide, 0, menuData);
    }
    self->buttonGuide = (CButtonGuide *)guide;
    CButtonGuide_SetPos(self->buttonGuide, &self->keyPos[74]);
    CButtonGuide_SetWide(self->buttonGuide, g_graphics->widescreen);
    /* question whether the text is right, then the message window */
    dialog = operator_new(0x134, 0);
    if (dialog != NULL) {
        dialog = MenuDialogYesNo_ctor(dialog);
    }
    self->confirmDialog = dialog;
    MenuDialogYesNo_Load(self->confirmDialog, menuData);
    MenuDialogYesNo_Start(self->confirmDialog);
    dialog = operator_new(0xEC, 0);
    if (dialog != NULL) {
        dialog = MenuDialogOk_ctor(dialog);
    }
    self->messageDialog = dialog;
    MenuDialogOk_Load(self->messageDialog, menuData);
    MenuDialogOk_Start(self->messageDialog);
}
}
#pragma cplusplus reset
#pragma pop
