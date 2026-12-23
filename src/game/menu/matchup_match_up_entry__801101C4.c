/* game/menu/matchup_match_up_entry__801101C4.c: CMatchUpEntry_WaitLoad. Belongs to game/menu/matchup_match_up_entry.c, kept apart because its declarations differ from its neighbours'. */
/* 801101C4 size 0xB20 proven: C0000 screen, texts "Press the A Button to make an entry", Wii Remote Data */
#include "wb/menu.h"

#pragma dont_inline off
#pragma inline_depth(8)
#pragma always_inline on
#pragma cplusplus on
#pragma readonly_strings on
extern "C" {
typedef struct Anm {
    u8 unk0[0x20];
    s32 maxFrame;               /* 0x20 */
    f32 rate;
} Anm;

typedef struct AnmNames1 {
    const char *names[1];
} AnmNames1;

typedef struct AnmNames2 {
    const char *names[2];
} AnmNames2;

typedef struct EntryPicture {
    void *model;
    Vec3f *pos;
    Anm **anms;
    s32 anmCount;
} EntryPicture;

typedef struct EntryFrame {
    void *model;
    Vec3f *pos;
} EntryFrame;

/* one place for a player that connects */
typedef struct EntryPlayer {
    void *record;
    EntryPicture *panel;        /* 0x04 */
    EntryPicture *window;       /* 0x08 */
    EntryPicture *arrows;       /* 0x0C */
    EntryPicture *number;       /* 0x10 */
    EntryFrame *frame;          /* 0x14 */
    CButtonGuide *guides[2];    /* 0x18 */
    u8 state;
    u8 unk21[3];
} EntryPlayer;

typedef struct MatchUpEntry {
    u8 unk0[8];
    EntryFrame frames[4];       /* 0x08 */
    EntryPicture pictures[17];  /* 0x28 four of each kind and one more */
    EntryPicture message;       /* 0x138 number of the player that a message is for */
    EntryFrame back;            /* 0x148 */
    CTextPaneSet *paneSets;     /* 0x150 */
    const char *texts[20];      /* 0x154 */
    const char *stateTexts[5];  /* 0x1A4 */
    EntryPlayer players[4];     /* 0x1B8 */
    u8 unk248[0x20];
    void *res;                  /* 0x268 */
    CButtonGuide *guides[4];    /* 0x26C */
    CButtonGuide *guides2[4];   /* 0x27C */
    Vec3f scale;                /* 0x28C */
    u8 records[4][0x2C];        /* 0x298 */
    void *dialog;               /* 0x348 */
} MatchUpEntry;

typedef struct FrameInfo {
    const char *model;
    const char *texture;
    u8 pane;                    /* 0x08 */
} FrameInfo;

typedef struct PictureInfo {
    const char *model;
    const char *texture;
    u8 pane;                    /* 0x08 */
    u8 anmCount;
    const char **anmNames;      /* 0x0C */
    s32 *anmKinds;              /* 0x10 */
} PictureInfo;

typedef struct TextId {
    s32 file;
    s32 group;
    s32 index;
} TextId;

extern void *gMenuData;
extern void *gFontMgr;
extern void *gTextData;
extern void *gGameData;
extern void *gPadErrTask;
extern void *g_sceneManager;
extern u8 *g_graphics;
extern const char lbl_8025D6B4[]; /* "C0000", then "C_4L" at +6 */
extern u8 gMatchUpEntryFlag;    /* go straight to phase 4 */

void *operator_new(u32 size, s32 heap);
void *operator_new_array(u32 size, s32 heap);
void *__construct_new_array(void *block, CTextPaneSet *(*ctor)(CTextPaneSet *), void *(*dtor)(CTextPaneSet *, s32), u32 size, u32 count);
void *memset(void *dst, int value, u32 size);
void *memcpy(void *dst, const void *src, u32 size);
void MenuData_Update(void *self);
s32 MenuData_IsReady(void *self);
void *MenuData_GetFile(void *self, s32 index);
s32 FontMgr_IsFontLoaded(void *self, s32 font);
s32 TextData_IsReady(void *self);
const char *TextData_GetText(void *self, s32 file, s32 group, s32 index);
void *G3dResource_ctor(void *self, void *file);
void *G3dResource_GetResTexByName(void *self, const char *name);
void *Model_ctorResByName(void *self, void *res, const char *name);
void *Model_dtor(void *self, s32 mode);
s32 Model_FindNode(void *self, const char *name, void **node);
void Model_SetZTest(void *self, s32 enabled);
void Model_BindTexture(void *self, void **texture);
void Model_SetAnim(void *self, void *obj);
CTextPaneSet *CTextPaneSet_ctor(CTextPaneSet *self);
void *CTextPaneSet_dtor(CTextPaneSet *self, s32 mode);
void CTextPaneSet_CreateFromNode(CTextPaneSet *self, void **node);
CTextPane *CTextPaneSet_GetPane(CTextPaneSet *self, u32 index);
Anm *Anm_ctorName(void *self, void *res, void *model, s32 kind, const char *name, s32 loop);
void Anm_Stop(Anm *self);
void Anm_SetRate(Anm *self, f32 rate);
void Anm_SetFrame(Anm *self, f32 frame);
void *Anm_GetObj(Anm *self);
void *SceneManager_GetLayer(void *self, s32 layer);
void SceneLayer_GetViewport(void *self, s32 *x, s32 *y, s32 *width, s32 *height);
void *MenuDialogOk_ctor(void *self);
void MenuDialogOk_Load(void *self, void *menuData);
void MenuDialogOk_Start(void *self);
CButtonGuide *CButtonGuide_ctor(void *self, s32 kind, void *menuData);
void CButtonGuide_SetWide(CButtonGuide *self, s32 wide);
void CButtonGuide_SetPos(CButtonGuide *self, const Vec3f *pos);
void CMatchUpEntry_BuildDataLists(MatchUpEntry *self);
void CMatchUpEntry_SetPhase(MatchUpEntry *self, s32 phase);
void GameData_InitVersusProfiles(void *self);
void CPadErrTask_SetWatch(void *self, s32 pad, s32 watch);

/* Waits for the menu files, fonts and texts, then builds the entry screen of the match-up menus, where up to
 * four players join and choose their data. Returns 0 while loading, 1 when the screen is ready. */
s32 CMatchUpEntry_WaitLoad(MatchUpEntry *self) {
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

    /* open the menu file */
    void *res = operator_new(4, 1);
    if (res != NULL) {
        res = G3dResource_ctor(res, MenuData_GetFile(gMenuData, 0));
    }
    self->res = res;

    /* the layout model only gives the places */
    const char *name;
    s32 kind;
    void *layouts[1];
    layouts[0] = operator_new(0x34, 1);
    if (layouts[0] != NULL) {
        layouts[0] = Model_ctorResByName(layouts[0], self->res, lbl_8025D6B4);
    }
    void *node = NULL;
    self->paneSets = (CTextPaneSet *)__construct_new_array(operator_new_array(17 * sizeof(CTextPaneSet) + 0x10, 1),
                                                           CTextPaneSet_ctor, CTextPaneSet_dtor, sizeof(CTextPaneSet), 17);
    memset(self->paneSets, 0, 17 * sizeof(CTextPaneSet));
    /* places: background, then four for each player; the last one is the button help */
    const char *paneNodes[17] = {
        "Model045",
        "Model010", "Model011", "Model012", "BtnHelp1",
        "Model020", "Model021", "Model022", "BtnHelp2",
        "Model030", "Model031", "Model032", "BtnHelp3",
        "Model040", "Model041", "Model042", "BtnHelp4",
    };
    s32 x;
    s32 y;
    s32 width;
    s32 height;
    SceneLayer_GetViewport(SceneManager_GetLayer(g_sceneManager, 18), &x, &y, &width, &height);
    s32 center = (x + width) / 2;
    for (s32 i = 0; i < 17; i++) {
        char name[0x20];

        memset(name, 0, sizeof(name));
        memcpy(name, paneNodes[i], sizeof(name));
        Model_FindNode(layouts[0], name, &node);
        CTextPaneSet_CreateFromNode(&self->paneSets[i], &node);
        CTextPaneSet *paneSet = &self->paneSets[i];
        switch (i) {
        /* these stay where they are, all other places are moved for the wide screen */
        case 0:
        case 3:
        case 7:
        case 11:
        case 15:
            break;
        default:
            paneSet->pos.x = (paneSet->pos.x - (f32)center) * self->scale.x + (f32)center;
            break;
        }
        for (u32 k = 0; k < paneSet->count; k++) {
            CTextPaneSet_GetPane(paneSet, k)->pos.x =
                (CTextPaneSet_GetPane(paneSet, k)->pos.x - (f32)center) * self->scale.x + (f32)center;
        }
    }
    if (layouts[0] != NULL) {
        Model_dtor(layouts[0], 1);
    }

    /* background and one frame per player */
    void *texture = NULL;
    void *backModel = operator_new(0x34, 1);
    if (backModel != NULL) {
        backModel = Model_ctorResByName(backModel, self->res, lbl_8025D6B4 + 6);
    }
    self->back.model = backModel;
    Model_SetZTest(self->back.model, 1);
    self->back.pos = &self->paneSets[0].pos;

    FrameInfo frameInfos[4] = {
        {"C_m47", "main01_06", 3},
        {"C_m47", "main01_06", 7},
        {"C_m47", "main01_06", 11},
        {"C_m47", "main01_06", 15},
    };
    for (s32 i = 0; i < 4; i++) {
        EntryFrame *frame = &self->frames[i];
        void *model = operator_new(0x34, 1);

        if (model != NULL) {
            model = Model_ctorResByName(model, self->res, frameInfos[i].model);
        }
        frame->model = model;
        Model_SetZTest(frame->model, 1);
        frame->pos = &self->paneSets[frameInfos[i].pane].pos;
        texture = G3dResource_GetResTexByName(self->res, frameInfos[i].texture);
        Model_BindTexture(frame->model, &texture);
    }

    static const AnmNames1 sCursorAnms = {{"c_m36_01"}};
    AnmNames1 cursorAnms = sCursorAnms;
    s32 cursorKinds[1] = {2};
    const char *panelAnms[3] = {"m32_01", "m32_03", "m32_01"};
    s32 panelKinds[3] = {2, 2, 0};
    static const AnmNames2 sArrowAnms = {{"C_m02L", "C_m02R"}};
    AnmNames2 arrowAnms = sArrowAnms;
    s32 arrowKinds[2] = {2, 2};
    static const AnmNames2 sReadyAnms = {{"C_WR01on", "C_WR01of"}};
    AnmNames2 readyAnms = sReadyAnms;
    s32 readyKinds[2] = {2, 2};
    static const AnmNames1 sStartAnms = {{"F_m06_01"}};
    AnmNames1 startAnms = sStartAnms;
    s32 startKinds[1] = {2};
    /* model, texture, place, number of animations, their names and types: 4 numbers, 4 panels, 4 data windows, 4 pairs of arrows, 1 more */
    PictureInfo pictureInfos[17] = {
        {"C_m36", "main01_06", 2, 1, cursorAnms.names, cursorKinds},
        {"C_m37", "main01_06", 6, 1, cursorAnms.names, cursorKinds},
        {"C_m38", "main01_06", 10, 1, cursorAnms.names, cursorKinds},
        {"C_m39", "main01_06", 14, 1, cursorAnms.names, cursorKinds},
        {"C_WR01", "main01_06", 1, 2, readyAnms.names, readyKinds},
        {"C_WR01", "main01_06", 5, 2, readyAnms.names, readyKinds},
        {"C_WR01", "main01_06", 9, 2, readyAnms.names, readyKinds},
        {"C_WR01", "main01_06", 13, 2, readyAnms.names, readyKinds},
        {"C_m04", "main01_06", 1, 3, panelAnms, panelKinds},
        {"C_m04", "main01_06", 5, 3, panelAnms, panelKinds},
        {"C_m04", "main01_06", 9, 3, panelAnms, panelKinds},
        {"C_m04", "main01_06", 13, 3, panelAnms, panelKinds},
        {"C_m05", "main01_06", 1, 2, arrowAnms.names, arrowKinds},
        {"C_m05", "main01_06", 5, 2, arrowAnms.names, arrowKinds},
        {"C_m05", "main01_06", 9, 2, arrowAnms.names, arrowKinds},
        {"C_m05", "main01_06", 13, 2, arrowAnms.names, arrowKinds},
        {"F_m06", "main01_06", 13, 1, startAnms.names, startKinds},
    };
    for (s32 i = 0; i < 17; i++) {
        EntryPicture *picture = &self->pictures[i];
        PictureInfo *info = &pictureInfos[i];
        void *model = operator_new(0x34, 1);

        if (model != NULL) {
            model = Model_ctorResByName(model, self->res, info->model);
        }
        picture->model = model;
        Model_SetZTest(picture->model, 1);
        picture->pos = &self->paneSets[info->pane].pos;
        texture = G3dResource_GetResTexByName(self->res, info->texture);
        Model_BindTexture(picture->model, &texture);
        /* load the animations of the picture, all standing still */
        picture->anms = (Anm **)operator_new_array(info->anmCount * sizeof(Anm *), 1);
        picture->anmCount = info->anmCount;
        const char **names = info->anmNames;
        for (s32 k = 0; k < picture->anmCount; k++) {
            name = names[k];
            kind = info->anmKinds[k];
            Anm *anm = (Anm *)operator_new(0x28, 1);

            if (anm != NULL) {
                anm = Anm_ctorName(anm, self->res, picture->model, kind, name, 0);
            }
            picture->anms[k] = anm;
            Anm_Stop(picture->anms[k]);
            Anm_SetRate(picture->anms[k], 0.0f);
        }
        /* probably meant as "8 to 11"; as written it is true for 0 to 8 */
        if (i <= 8 && i <= 11) {
            Anm_SetFrame(picture->anms[0], 0.0f);
            Anm_Stop(picture->anms[0]);
            Model_SetAnim(picture->model, Anm_GetObj(picture->anms[0]));
        }
    }

    /* controller number that is shown with a message */
    PictureInfo messageInfo = {"e_m35", "main01_06", 2, 1, cursorAnms.names};
    void *model = operator_new(0x34, 1);
    if (model != NULL) {
        model = Model_ctorResByName(model, self->res, messageInfo.model);
    }
    self->message.model = model;
    Model_SetZTest(self->message.model, 1);
    texture = G3dResource_GetResTexByName(self->res, messageInfo.texture);
    Model_BindTexture(self->message.model, &texture);
    self->message.anms = (Anm **)operator_new_array(pictureInfos[0].anmCount * sizeof(Anm *), 1);
    self->message.anmCount = pictureInfos[0].anmCount;
    const char **names = pictureInfos[0].anmNames;
    for (s32 k = 0; k < self->message.anmCount; k++) {
        name = names[k];
        Anm *anm = (Anm *)operator_new(0x28, 1);

        if (anm != NULL) {
            anm = Anm_ctorName(anm, self->res, self->message.model, 2, name, 1);
        }
        self->message.anms[k] = anm;
        Anm_Stop(self->message.anms[k]);
        Anm_SetRate(self->message.anms[k], 0.0f);
    }

    /* message window with an OK button */
    void *dialog = operator_new(0xEC, 1);
    if (dialog != NULL) {
        dialog = MenuDialogOk_ctor(dialog);
    }
    self->dialog = dialog;
    MenuDialogOk_Load(self->dialog, gMenuData);
    MenuDialogOk_Start(self->dialog);

    /* text ids (file, group, index) of titles, help lines, labels and messages */
    TextId textIds[20] = {
        {15, 0, 1277},
        {15, 0, 1278},
        {15, 0, 1279},
        {15, 0, 1280},
        {15, 0, 1684},
        {15, 1, 1684},
        {15, 0, 1679},
        {15, 0, 1682},
        {15, 0, 1684},
        {15, 0, 1694},
        {15, 1, 1694},
        {15, 0, 1201},
        {15, 0, 7430},
        {15, 0, 7937},
        {31, 0, 5010},
        {31, 0, 5017},
        {31, 0, 5012},
        {31, 0, 5011},
        {15, 0, 7945},
        {15, 0, 7946},
    };
    for (s32 i = 0; i < 20; i++) {
        self->texts[i] = TextData_GetText(gTextData, textIds[i].file, textIds[i].group, textIds[i].index);
    }
    memset(self->stateTexts, 0, sizeof(self->stateTexts));
    self->stateTexts[2] = TextData_GetText(gTextData, 15, 0, 1224);
    self->stateTexts[4] = TextData_GetText(gTextData, 15, 1, 1224);

    /* two kinds of button help for each player */
    s32 guidePanes[4] = {4, 8, 12, 16};
    for (s32 i = 0; i < 4; i++) {
        CButtonGuide *guide = (CButtonGuide *)operator_new(sizeof(CButtonGuide), 1);

        if (guide != NULL) {
            guide = CButtonGuide_ctor(guide, 4, gMenuData);
        }
        self->guides[i] = guide;
        CButtonGuide_SetWide(self->guides[i], g_graphics[0x18]);
        CButtonGuide_SetPos(self->guides[i], &self->paneSets[guidePanes[i]].pos);
    }
    for (s32 i = 0; i < 4; i++) {
        CButtonGuide *guide = (CButtonGuide *)operator_new(sizeof(CButtonGuide), 1);

        if (guide != NULL) {
            guide = CButtonGuide_ctor(guide, 5, gMenuData);
        }
        self->guides2[i] = guide;
        CButtonGuide_SetWide(self->guides2[i], g_graphics[0x18]);
        CButtonGuide_SetPos(self->guides2[i], &self->paneSets[guidePanes[i]].pos);
    }

    memset(self->players, 0, sizeof(self->players));
    for (s32 i = 0; i < 4; i++) {
        /* give each player his own pictures */
        EntryPlayer *player = &self->players[i];

        player->panel = &self->pictures[i + 4];
        player->window = &self->pictures[i + 8];
        player->arrows = &self->pictures[i + 12];
        player->number = &self->pictures[i];
        player->frame = &self->frames[i];
        player->guides[0] = self->guides[i];
        player->guides[0]->pad = i;
        player->guides[1] = self->guides2[i];
        player->guides[1]->pad = i;

        EntryPicture *panel = player->panel;
        Anm_SetFrame(panel->anms[1], (f32)panel->anms[1]->maxFrame);
        Model_SetAnim(panel->model, Anm_GetObj(panel->anms[1]));
    }
    /* lists of save data, empty profiles, and no controller checks for now */
    CMatchUpEntry_BuildDataLists(self);
    GameData_InitVersusProfiles(gGameData);
    for (s32 i = 0; i < 4; i++) {
        CPadErrTask_SetWatch(gPadErrTask, i, 0);
    }
    /* start with joining, or with the data choice when coming back to this screen */
    CMatchUpEntry_SetPhase(self, 2);
    if (gMatchUpEntryFlag) {
        CMatchUpEntry_SetPhase(self, 4);
    }
    gMatchUpEntryFlag = 0;
    return 1;
}
}
#pragma cplusplus reset
