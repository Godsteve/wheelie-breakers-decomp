/* game/menu/matchup_match_up_opponent__800F4F20.c: CMatchUpOpponentSelect_WaitLoad. Belongs to game/menu/matchup_match_up_opponent.c, kept apart because its declarations differ from its neighbours'. */
/* 800F4F20 size 0xD28 proven: C5000 screen, text "Select Computer Opponent" and character names */
#include "wb/menu.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#pragma readonly_strings on
extern "C" {
typedef struct Anm {
    /* 0x00 */ u8 unk0[0x20];
    /* 0x20 */ s32 length;
} Anm;

/* nw4r::g3d::ResNode: a checked pointer to one node of a model file */
typedef struct ResNodeData {
    /* 0x00 */ u8 unk0[0x38];
    /* 0x38 */ Vec3f translate;
} ResNodeData;
typedef ResNodeData *ResNode;

/* the choice of the opponents of a match-up race: fifteen characters and the start button */
typedef struct OpponentSelect {
    /* 0x000 */ u8 unk0[8];
    /* 0x008 */ CTextPaneSet *paneSets;
    /* 0x00C */ const char *texts[21];  /* [0] title, [1..15] names, [16] locked, [18] help */
    /* 0x060 */ u8 unk60[0xC];
    /* 0x06C */ s32 cursor;
    /* 0x070 */ u8 unk70[0x18];
    /* 0x088 */ u8 unk88[8];
    /* 0x090 */ void *models[17];
    /* 0x0D4 */ void *posModels[17];
    /* 0x118 */ void *lockedModels[15];
    /* 0x154 */ Anm *lockedAnms[15];
    /* 0x190 */ Anm *anms[62];          /* four for each button */
    /* 0x288 */ Vec3f modelPos[17];
    /* 0x354 */ u8 unk354[0x10C];
    /* 0x460 */ s32 isSelected[15];
    /* 0x49C */ s32 opponentCount;
    /* 0x4A0 */ s32 selectedCount;
    /* 0x4A4 */ s32 unk4A4;
    /* 0x4A8 */ s32 unk4A8;
    /* 0x4AC */ s32 isOpen[15];
    /* 0x4E8 */ void *ridePreview;
    /* 0x4EC */ CButtonGuide *buttonGuide;
    /* 0x4F0 */ u8 widescreen;
    /* 0x4F4 */ f32 widthScale;
    /* 0x4F8 */ u8 isPreviewVisible;
    /* 0x4FA */ s16 character;
    /* 0x4FC */ s32 playerCount;
    /* 0x500 */ Vec3f newMarkOffset;
    /* 0x50C */ CNewMark *newMarks[15];
    /* 0x548 */ u8 isNew[15];
    /* 0x557 */ u8 canStart;            /* the last button can be used once an opponent is chosen */
} OpponentSelect;

typedef struct SaveSlot {
    u8 unk0[0x8A0];
    u32 openCharacters;         /* 0x8A0 one bit for each character */
    u8 unk8A4[0x120];
    u32 newCharacters;          /* 0x9C4 one bit for each character */
} SaveSlot;

typedef struct GameData {
    u8 unk0[0x7B35];
    u8 isChanged;               /* 0x7B35 */
} GameData;

typedef struct GraphicsSystem {
    /* 0x00 */ u8 unk0[0x18];
    /* 0x18 */ u8 widescreen;
} GraphicsSystem;

typedef struct TextId {
    s32 file;
    s32 group;
    s32 index;
} TextId;

extern GameData *gGameData;
extern GraphicsSystem *g_graphics;
extern void *gMenuData;
extern void *gFontMgr;
extern void *gTextData;
extern s32 lbl_802742B0[16];    /* frame of the locked picture of each opponent */
extern s32 lbl_802742F0[4];     /* number of opponents to choose for 1, 2, 3 and 4 players */
extern const char lbl_80259BD0[]; /* "C5000", then the names of the textures */
extern const char lbl_80267C2C[]; /* "%s::%s: Object not valid." */
extern const char lbl_80267C48[]; /* "g3d_resnode_ac.h" */
extern const char lbl_803B11B0[8]; /* "ResNode" */
extern const char lbl_803B16B8[4]; /* "ref" */

void Panic__Q24nw4r2dbFPCciPCce(const char *file, int line, const char *format, ...);
void *operator_new(u32 size, s32 heap);
void *operator_new_array(u32 size, s32 heap);
void *__construct_new_array(void *block, CTextPaneSet *(*ctor)(CTextPaneSet *), void *(*dtor)(CTextPaneSet *, s32), u32 size, u32 count);
void *memset(void *dst, int value, u32 size);
void *memcpy(void *dst, const void *src, u32 size);
void MenuData_Update(void *self);
s32 MenuData_IsReady(void *self);
void *MenuData_GetFile(void *self, s32 index);
void MenuData_SetTitle(void *self, const char *title);
void MenuData_SetHelpText(void *self, const char *text);
s32 FontMgr_IsFontLoaded(void *self, s32 font);
s32 TextData_IsReady(void *self);
const char *TextData_GetText(void *self, s32 file, s32 group, s32 index);
void *G3dResource_ctor(void *self, void *file);
void G3dResource_dtor(void *self, s32 flag);
void *G3dResource_GetResTexByName(void *self, const char *name);
void *Model_ctorResByName(void *self, void *res, const char *name);
void *Model_dtor(void *self, s32 mode);
s32 Model_FindNode(void *self, const char *name, ResNode *node);
void Model_BindTexture(void *self, void **texture);
void Model_SetAnim(void *self, void *obj);
void Model_ClearOutlineIds(void *self);
CTextPaneSet *CTextPaneSet_ctor(CTextPaneSet *self);
void *CTextPaneSet_dtor(CTextPaneSet *self, s32 mode);
void CTextPaneSet_CreateFromNode(CTextPaneSet *self, ResNode *node);
CTextPane *CTextPaneSet_GetPane(CTextPaneSet *self, u32 index);
Anm *Anm_ctorName(void *self, void *res, void *model, s32 kind, const char *name, s32 loop);
void Anm_Restart(Anm *self);
void Anm_SetFrame(Anm *self, f32 frame);
void Anm_SetRate(Anm *self, f32 rate);
void *Anm_GetObj(Anm *self);
CButtonGuide *CButtonGuide_ctor(void *self, s32 kind, void *menuData);
void CButtonGuide_SetWide(CButtonGuide *self, s32 wide);
void CButtonGuide_SetPos(CButtonGuide *self, const Vec3f *pos);
CNewMark *CNewMark_ctor(void *self, void *menuData);
s32 GameData_GetPlayerCount(GameData *self);
SaveSlot *GameData_GetActiveSlot(GameData *self);

void CNewMark_SetScale(CNewMark *self, const Vec3f *offset);
void CNewMark_SetWide(CNewMark *self, s32 isWide);
void *CRidePreview_ctor(void *self);
void CRidePreview_Load(void *self);
void CRidePreview_SetViewCount(void *self, s32 count);
void CRidePreview_SetOpponentView(void *self);
void CRidePreview_SetBike(void *self, s32 view, s16 bike, s16 colour);
void CRidePreview_SetRider(void *self, s16 character, s16 costume);

/* the characters behind the buttons; the first constant of this file */
static const s16 sCharacters[15] = {1, 2, 4, 5, 6, 3, 7, 8, 10, 9, 11, 12, 15, 13, 14};

/* sounds of the voice of each character: three to choose from */
static const s32 sVoices[15][3] = {
    {845, 846, 847},
    {381, 382, 383},
    {243, 244, 245},
    {480, 481, 482},
    {531, 532, 533},
    {751, 752, 753},
    {292, 293, 294},
    {574, 575, 576},
    {336, 337, 338},
    {709, 710, 711},
    {433, 434, 435},
    {802, 803, 804},
    {901, 902, 903},
    {617, 618, 619},
    {663, 664, 665},
};

static inline ResNodeData *ResNode_ref(ResNode *self) {
    if (*self == NULL) {
        Panic__Q24nw4r2dbFPCciPCce(lbl_80267C48, 0x2C, lbl_80267C2C, lbl_803B11B0, lbl_803B16B8);
    }
    return *self;
}

static inline Vec3f *ResNode_GetTranslate(ResNode *self) {
    return &ResNode_ref(self)->translate;
}

static inline void Button_Play(OpponentSelect *self, s32 button, s32 anm) {
    s32 no = button * 4 + anm;

    Anm_Restart(self->anms[no]);
    Model_SetAnim(self->models[button], Anm_GetObj(self->anms[no]));
}

/* Waits for the menu files, fonts and texts, then builds the opponent select screen: 15 character buttons, the
 * start button, locked pictures, texts, NEW marks and the 3D preview. Returns 0 while still loading, 1 when the
 * screen is ready. */
s32 CMatchUpOpponentSelect_WaitLoad(OpponentSelect *self) {
    MenuData_Update(gMenuData);
    if (!MenuData_IsReady(gMenuData)) {
        return 0;
    }
    if (!FontMgr_IsFontLoaded(gFontMgr, 1)) {
        return 0;
    }
    if (!FontMgr_IsFontLoaded(gFontMgr, 2)) {
        return 0;
    }
    if (!TextData_IsReady(gTextData)) {
        return 0;
    }

    /* on a wide screen everything is made narrower by 3/4 */
    self->widescreen = 0;
    self->widthScale = 1.0f;
    self->newMarkOffset.x = -75.0f;
    self->newMarkOffset.y = 0.0f;
    self->newMarkOffset.z = -10.0f;
    if (g_graphics->widescreen) {
        self->widescreen = 1;
        self->widthScale = 0.75f;
    }
    self->newMarkOffset.x *= self->widthScale;

    void *file = MenuData_GetFile(gMenuData, 0);
    void *res[1];
    /* open the menu file; it is only needed while building */
    res[0] = operator_new(4, 1);
    if (res[0] != NULL) {
        res[0] = G3dResource_ctor(res[0], file);
    }
    void *layouts[1];
    layouts[0] = operator_new(0x34, 1);
    if (layouts[0] != NULL) {
        layouts[0] = Model_ctorResByName(layouts[0], res[0], lbl_80259BD0);
    }

    /* the layout model only gives the places */
    ResNode node = NULL;
    /* text panes for 15 characters, the start button and the button help */
    self->paneSets = (CTextPaneSet *)__construct_new_array(operator_new_array(17 * sizeof(CTextPaneSet) + 0x10, 1),
                                                           CTextPaneSet_ctor, CTextPaneSet_dtor, sizeof(CTextPaneSet), 17);
    memset(self->paneSets, 0, 17 * sizeof(CTextPaneSet));
    const char *paneNodes[17] = {
        "Model501", "Model502", "Model503", "Model504", "Model505", "Model506", "Model507", "Model508", "Model509",
        "Model510", "Model511", "Model512", "Model513", "Model514", "Model515", "Model516", "BtnHelp",
    };
    for (s32 i = 0; i < 17; i++) {
        char name[0x20];

        memset(name, 0, sizeof(name));
        memcpy(name, paneNodes[i], sizeof(name));
        void *model = operator_new(0x34, 1);
        if (model != NULL) {
            model = Model_ctorResByName(model, res[0], lbl_80259BD0);
        }
        self->posModels[i] = model;
        if (Model_FindNode(self->posModels[i], name, &node)) {
            Vec3f *translate = ResNode_GetTranslate(&node);

            self->modelPos[i].x = translate->x;
            self->modelPos[i].y = translate->y;
            self->modelPos[i].z = translate->z;
            if (self->widescreen) {
                /* move towards the middle of the screen (x = 320) */
                self->modelPos[i].x = self->widthScale * (self->modelPos[i].x - 320.0f) + 320.0f;
            }
        }
        CTextPaneSet_CreateFromNode(&self->paneSets[i], &node);
        if (self->widescreen) {
            s32 count = self->paneSets[i].count;

            for (s32 k = 0; k < count; k++) {
                CTextPane *pane = CTextPaneSet_GetPane(&self->paneSets[i], k);

                /* text panes are moved and narrowed the same way */
                pane->pos.x = (pane->pos.x - 320.0f) * self->widthScale + 320.0f;
                pane->scale.x *= self->widthScale;
            }
        }
    }

    /* the buttons */
    const char *modelNames[17] = {
        "C_m21", "C_m21", "C_m21", "C_m21", "C_m21", "C_m21", "C_m21", "C_m21", "C_m21",
        "C_m21", "C_m21", "C_m21", "C_m21", "C_m21", "C_m21", "C_m01", "Btn3A",
    };
    const char *anmNames[4] = {"Stwin_1P", "Stwin_com", "Stwin_3P", "Stwin_fp"};
    const char *startAnmNames[2] = {"m32_01", "m32_02"};
    s32 anmKinds[4] = {2, 2, 2, 4};
    for (s32 i = 0; i < 17; i++) {
        void *model = operator_new(0x34, 1);

        if (model != NULL) {
            model = Model_ctorResByName(model, res[0], modelNames[i]);
        }
        self->models[i] = model;
        /* textures: 0-14 characters, 15 start button, 16 button help */
        if (i < 15) {
            void *texture = G3dResource_GetResTexByName(res[0], lbl_80259BD0 + 6);

            Model_BindTexture(self->models[i], &texture);
            texture = G3dResource_GetResTexByName(res[0], lbl_80259BD0 + 0x15);
            Model_BindTexture(self->models[i], &texture);
        } else if (i == 15) {
            void *texture = G3dResource_GetResTexByName(res[0], lbl_80259BD0 + 0x23);

            Model_BindTexture(self->models[i], &texture);
        } else if (i == 16) {
            void *texture = G3dResource_GetResTexByName(res[0], lbl_80259BD0 + 0x23);

            Model_BindTexture(self->models[i], &texture);
            texture = G3dResource_GetResTexByName(res[0], lbl_80259BD0 + 0x2D);
            Model_BindTexture(self->models[i], &texture);
        }
        Model_ClearOutlineIds(self->models[i]);
    }
    for (s32 i = 0; i < 16; i++) {
        for (s32 k = 0; k < 4; k++) {
            /* four animations per button; the start button has only two */
            s32 no = i * 4 + k;

            if (i != 15) {
                if (k != 3) {
                    Anm *anm = (Anm *)operator_new(0x28, 1);

                    if (anm != NULL) {
                        anm = Anm_ctorName(anm, res[0], self->models[i], anmKinds[k], anmNames[k], 1);
                    }
                    self->anms[no] = anm;
                } else {
                    Anm *anm = (Anm *)operator_new(0x28, 1);

                    if (anm != NULL) {
                        anm = Anm_ctorName(anm, res[0], self->models[i], anmKinds[k], anmNames[k], 0);
                    }
                    self->anms[no] = anm;
                    /* the fourth one is held at one frame, which picks the face of the character */
                    Anm_SetFrame(self->anms[no], lbl_802742B0[i]);
                    Model_SetAnim(self->models[i], Anm_GetObj(self->anms[no]));
                    Anm_SetRate(self->anms[no], 0.0f);
                }
            } else if (k != 2 && k != 3) {
                Anm *anm = (Anm *)operator_new(0x28, 1);

                if (anm != NULL) {
                    anm = Anm_ctorName(anm, res[0], self->models[i], anmKinds[k], startAnmNames[k], 1);
                }
                self->anms[no] = anm;
            }
        }
    }

    /* the pictures of the characters that are still locked */
    const char *lockedNames[15] = {
        "C_m12", "C_m12", "C_m12", "C_m12", "C_m12", "C_m12", "C_m12", "C_m12",
        "C_m12", "C_m12", "C_m12", "C_m12", "C_m12", "C_m12", "C_m12",
    };
    for (s32 i = 0; i < 15; i++) {
        void *model = operator_new(0x34, 1);

        if (model != NULL) {
            model = Model_ctorResByName(model, res[0], lockedNames[i]);
        }
        self->lockedModels[i] = model;
        void *texture = G3dResource_GetResTexByName(res[0], lbl_80259BD0 + 6);
        Model_BindTexture(self->lockedModels[i], &texture);
        texture = G3dResource_GetResTexByName(res[0], lbl_80259BD0 + 0x15);
        Model_BindTexture(self->lockedModels[i], &texture);
        Model_ClearOutlineIds(self->lockedModels[i]);
        Anm *anm = (Anm *)operator_new(0x28, 1);
        if (anm != NULL) {
            anm = Anm_ctorName(anm, res[0], self->lockedModels[i], anmKinds[3], anmNames[3], 0);
        }
        self->lockedAnms[i] = anm;
        Anm_SetFrame(self->lockedAnms[i], lbl_802742B0[i]);
        Model_SetAnim(self->lockedModels[i], Anm_GetObj(self->lockedAnms[i]));
        Anm_SetRate(self->lockedAnms[i], 0.0f);
    }

    /* button help */
    CButtonGuide *guide = (CButtonGuide *)operator_new(sizeof(CButtonGuide), 1);
    if (guide != NULL) {
        guide = CButtonGuide_ctor(guide, 0, gMenuData);
    }
    self->buttonGuide = guide;
    CButtonGuide_SetPos(self->buttonGuide, &self->modelPos[16]);
    CButtonGuide_SetWide(self->buttonGuide, g_graphics->widescreen);

    /* text ids (file, group, index): title, names, labels and help lines */
    TextId textIds[21] = {
        {15, 0, 1331},
        {15, 0, 100},
        {15, 0, 101},
        {15, 0, 102},
        {15, 0, 106},
        {15, 0, 107},
        {15, 0, 103},
        {15, 0, 108},
        {15, 0, 109},
        {15, 0, 105},
        {15, 0, 104},
        {15, 0, 1342},
        {15, 0, 111},
        {15, 0, 114},
        {15, 0, 112},
        {15, 0, 113},
        {15, 0, 1347},
        {15, 0, 1348},
        {15, 0, 1752},
        {15, 0, 1201},
        {15, 0, 7429},
    };
    for (s32 i = 0; i < 21; i++) {
        self->texts[i] = TextData_GetText(gTextData, textIds[i].file, textIds[i].group, textIds[i].index);
    }
    memset(self->unk70, 0, sizeof(self->unk70));
    /* the resource and the layout model are no longer needed */
    if (res[0] != NULL) {
        G3dResource_dtor(res[0], 1);
    }
    if (layouts[0] != NULL) {
        Model_dtor(layouts[0], 1);
    }

    /* how many computer opponents may be chosen depends on the number of players */
    self->playerCount = GameData_GetPlayerCount(gGameData);
    self->opponentCount = lbl_802742F0[self->playerCount - 1];
    self->canStart = 0;
    /* a single player must choose an opponent before the start button can be reached; otherwise it is always open */
    if (self->playerCount == 1) {
        self->canStart = 1;
    }
    self->selectedCount = 0;
    self->cursor = 0;
    self->unk4A8 = 0;
    for (s32 i = 0; i < 15; i++) {
        self->isSelected[i] = 0;
    }
    for (s32 i = 0; i < 16; i++) {
        /* no button has the cursor yet */
        Button_Play(self, (u8)i, 1);
    }
    MenuData_SetTitle(gMenuData, self->texts[0]);
    MenuData_SetHelpText(gMenuData, self->texts[18]);

    for (s32 i = 0; i < 15; i++) {
        self->isOpen[i] = 0;
    }
    /* characters that the save file has unlocked (one bit per character id) */
    SaveSlot *slot = GameData_GetActiveSlot(gGameData);
    for (s32 i = 0; i < 15; i++) {
        if (slot->openCharacters & (1 << sCharacters[i])) {
            self->isOpen[i] = 1;
        }
    }
    /* start with the first character that is open */
    for (s32 i = 0; i < 15; i++) {
        if (self->isOpen[i] == 1) {
            self->cursor = i;
            break;
        }
    }
    Button_Play(self, (u8)self->cursor, 0);

    /* 3D preview with the bike and rider of the character at the cursor */
    void *preview = operator_new(0x244, 0);
    if (preview != NULL) {
        preview = CRidePreview_ctor(preview);
    }
    self->ridePreview = preview;
    CRidePreview_Load(self->ridePreview);
    CRidePreview_SetViewCount(self->ridePreview, 1);
    CRidePreview_SetOpponentView(self->ridePreview);
    self->character = sCharacters[self->cursor];
    CRidePreview_SetBike(self->ridePreview, 0, sCharacters[self->cursor], 0);
    CRidePreview_SetRider(self->ridePreview, sCharacters[self->cursor], 0);

    /* NEW marks for characters not looked at yet */
    memset(self->isNew, 0, sizeof(self->isNew));
    GameData_GetActiveSlot(gGameData);
    for (s32 i = 0; i < 15; i++) {
        if (slot->newCharacters & (1 << sCharacters[i])) {
            self->isNew[i] = 1;
        }
    }
    if (self->isNew[self->cursor]) {
        /* the first character is being looked at now: clear its NEW bit in the save file */
        u32 mask = 1 << sCharacters[self->cursor];

        mask = ~mask;
        GameData_GetActiveSlot(gGameData)->newCharacters &= mask;
        gGameData->isChanged = 1;
    }
    for (s32 i = 0; i < 15; i++) {
        /* one NEW picture per character, at 70 percent size */
        CNewMark *mark = (CNewMark *)operator_new(0x34, 1);

        if (mark != NULL) {
            mark = CNewMark_ctor(mark, gMenuData);
        }
        self->newMarks[i] = mark;
        Vec3f scale;
        scale.x = 0.7f;
        scale.y = 0.7f;
        scale.z = 0.7f;
        CNewMark_SetScale(self->newMarks[i], &scale);
        CNewMark_SetWide(self->newMarks[i], g_graphics->widescreen);
    }
    return 1;
}
}
#pragma cplusplus reset
