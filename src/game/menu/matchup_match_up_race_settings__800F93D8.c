/* game/menu/matchup_match_up_race_settings__800F93D8.c: CMatchUpRaceSettings_WaitLoad. Belongs to game/menu/matchup_match_up_race_settings.c, kept apart because its declarations differ from its neighbours'. */
/* 800F93D8 size 0xAB8 proven: C6000 screen, texts Rules, Course, Number of laps, Select music, Start Race */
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

typedef struct SettingRow {
    void *model;
    Vec3f *pos;
    Anm **anms;
    s32 anmCount;
} SettingRow;

/* the rules of a match-up race: mode, course, laps, music, start */
typedef struct RaceSettings {
    u8 unk0[8];
    SettingRow rows[6];         /* 0x08 the last is the marker of the row in use */
    CTextPaneSet *paneSets;     /* 0x68 */
    void *pictures[7];          /* 0x6C pictures of the courses */
    void *courseModel;          /* 0x88 */
    Anm *anms[14];              /* 0x8C */
    Vec3f picturePos;            /* 0xC4 */
    const char *texts[43];      /* 0xD0 */
    s32 row;                    /* 0x17C */
    s32 cursor[5];              /* 0x180 chosen value of each row */
    s32 unk194;
    u8 unk198[4];
    u8 isAccepted;              /* 0x19C */
    u8 bgmEnabled;              /* 0x19D */
    u8 unk19E[2];
    void *res;                  /* 0x1A0 */
    CNewMark *newMarks[3];      /* 0x1A4 */
    CButtonGuide *buttonGuide;  /* 0x1B0 */
    u8 widescreen;              /* 0x1B4 */
    f32 widthScale;             /* 0x1B8 */
    u8 isNewCourse[13];         /* 0x1BC */
    u8 isCourseOpen[13];        /* 0x1C9 */
    u8 isNewBgm[4];             /* 0x1D6 the last: there is new music */
} RaceSettings;

typedef struct SaveSlot {
    u8 unk0[0x89C];
    u32 openCourses;            /* 0x89C one bit for each course */
    u8 unk8A0[0x114];
    u32 newCourses;             /* 0x9B4 one bit for each course */
    u8 unk9B8[0x10];
    u32 newBgms;                /* 0x9C8 */
} SaveSlot;

typedef struct GameData {
    u8 unk0[0x7B35];
    u8 isChanged;               /* 0x7B35 */
} GameData;

typedef struct GraphicsSystem {
    /* 0x00 */ u8 unk0[0x18];
    /* 0x18 */ u8 widescreen;
} GraphicsSystem;

/* one row of the menu */
typedef struct RowInfo {
    const char *model;
    const char *texture;
    u8 pane;                    /* 0x08 */
    u8 anmCount;                /* 0x09 */
} RowInfo;

typedef struct TextId {
    s32 file;
    s32 group;
    s32 index;
} TextId;

typedef struct NameTable1 {
    const char *names[1];
} NameTable1;

typedef struct NameTable2 {
    const char *names[2];
} NameTable2;

extern GameData *gGameData;
extern GraphicsSystem *g_graphics;
extern void *gMenuData;
extern void *gFontMgr;
extern void *gTextData;
extern s32 lbl_80274710[5];     /* number of values of each row */
extern s32 lbl_80274724[13];    /* numbers of the courses in the save data */
extern const char lbl_8025A130[]; /* "C6000" */
extern const char lbl_80267C2C[]; /* "%s::%s: Object not valid." */
extern const char lbl_80267C48[]; /* "g3d_resnode_ac.h" */
extern const char lbl_803B11B0[8]; /* "ResNode" */
extern const char lbl_803B16D0[4]; /* "ref" */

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
void *G3dResource_GetResTexByName(void *self, const char *arrowAnmName);
void *Model_ctorResByName(void *self, void *res, const char *arrowAnmName);
void *Model_dtor(void *self, s32 mode);
s32 Model_FindNode(void *self, const char *arrowAnmName, ResNode *node);
void Model_BindTexture(void *self, void **texture);
void Model_SetAnim(void *self, void *obj);
void Model_ClearOutlineIds(void *self);
CTextPaneSet *CTextPaneSet_ctor(CTextPaneSet *self);
void *CTextPaneSet_dtor(CTextPaneSet *self, s32 mode);
void CTextPaneSet_CreateFromNode(CTextPaneSet *self, ResNode *node);
CTextPane *CTextPaneSet_GetPane(CTextPaneSet *self, u32 index);
Anm *Anm_ctorName(void *self, void *res, void *model, s32 kind, const char *arrowAnmName, s32 loop);
void Anm_Restart(Anm *self);
void Anm_Stop(Anm *self);
void Anm_SetRate(Anm *self, f32 rate);
void *Anm_GetObj(Anm *self);
CButtonGuide *CButtonGuide_ctor(void *self, s32 kind, void *menuData);
void CButtonGuide_SetWide(CButtonGuide *self, s32 wide);
void CButtonGuide_SetPos(CButtonGuide *self, const Vec3f *pos);
CNewMark *CNewMark_ctor(void *self, void *menuData);
s32 GameData_CheckFlag880(GameData *self, s32 flag);
SaveSlot *GameData_GetActiveSlot(GameData *self);

/* the first constant of this file; used by CMatchUpRaceSettings_Exec */
static const s32 sCourseBgm[13] = {0, 1, 2, 3, 4, 5, 6, 0, 1, 2, 3, 4, 5};

static inline ResNodeData *ResNode_ref(ResNode *self) {
    if (*self == NULL) {
        Panic__Q24nw4r2dbFPCciPCce(lbl_80267C48, 0x2C, lbl_80267C2C, lbl_803B11B0, lbl_803B16D0);
    }
    return *self;
}

static inline Vec3f *ResNode_GetTranslate(ResNode *self) {
    return &ResNode_ref(self)->translate;
}

static inline void SettingRow_Play(RaceSettings *self, u8 row, s32 first) {
    SettingRow *item = &self->rows[row];

    Anm_Restart(item->anms[first]);
    Model_SetAnim(item->model, Anm_GetObj(item->anms[first]));
    Anm_Restart(item->anms[first + 1]);
    Model_SetAnim(item->model, Anm_GetObj(item->anms[first + 1]));
}

/* Waits for the menu files, fonts and texts, then builds the race settings screen: rows, arrows, course
 * pictures, texts, NEW marks and the lists of open courses and music. Returns 0 while loading, 1 when the
 * screen is ready. */
s32 CMatchUpRaceSettings_WaitLoad(RaceSettings *self) {
    const char *rowAnmName;
    const char *arrowAnmName;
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
    if (g_graphics->widescreen) {
        self->widescreen = 1;
        self->widthScale = 0.75f;
    }

    void *res[1];
    /* open the menu file */
    res[0] = operator_new(4, 1);
    if (res[0] != NULL) {
        res[0] = G3dResource_ctor(res[0], MenuData_GetFile(gMenuData, 0));
    }
    self->res = res[0];
    self->unk194 = 0;

    /* the layout model only gives the places */
    void *layouts[1];
    layouts[0] = operator_new(0x34, 1);
    if (layouts[0] != NULL) {
        layouts[0] = Model_ctorResByName(layouts[0], self->res, lbl_8025A130);
    }
    ResNode node = NULL;
    self->paneSets = (CTextPaneSet *)__construct_new_array(operator_new_array(10 * sizeof(CTextPaneSet) + 0x10, 1),
                                                           CTextPaneSet_ctor, CTextPaneSet_dtor, sizeof(CTextPaneSet), 10);
    memset(self->paneSets, 0, 10 * sizeof(CTextPaneSet));
    /* places of the text panes: button help, four titles, four values and the last line (the 11th name is not used) */
    const char *paneNodes[11] = {
        "BtnHelp", "Model601", "Model602", "Model603", "Model604", "Model611", "Model612", "Model613", "Model614", "Model615", "Model616",
    };
    for (s32 i = 0; i < 10; i++) {
        char arrowAnmName[0x20];

        memset(arrowAnmName, 0, sizeof(arrowAnmName));
        memcpy(arrowAnmName, paneNodes[i], sizeof(arrowAnmName));
        Model_FindNode(layouts[0], arrowAnmName, &node);
        CTextPaneSet_CreateFromNode(&self->paneSets[i], &node);
        if (self->widescreen) {
            s32 count = self->paneSets[i].count;

            for (s32 k = 0; k < count; k++) {
                CTextPane *pane = CTextPaneSet_GetPane(&self->paneSets[i], k);

                /* move towards the middle of the screen (x = 320) */
                pane->pos.x = (pane->pos.x - 320.0f) * self->widthScale + 320.0f;
                pane->scale.x *= self->widthScale;
            }
        }
    }
    if (layouts[0] != NULL) {
        Model_dtor(layouts[0], 1);
    }

    /* the rows and the marker */
    void *texture = NULL;
    /* model, texture, text pane that gives the place, number of animations; the last one is the pair of arrows */
    RowInfo rowInfos[6] = {
        {"C_m04", "main01_06", 5, 6},
        {"C_m04", "main01_06", 6, 6},
        {"C_m04", "main01_06", 7, 6},
        {"C_m04", "main01_06", 8, 6},
        {"C_m04", "main01_06", 9, 6},
        {"C_m05", "main01_06", 5, 2},
    };
    const char *rowAnms[6] = {"m32_01", "m32_01", "m32_02", "m32_02", "m32_03", "m32_03"};
    s32 rowKinds[6] = {2, 0, 2, 0, 2, 0};
    static const NameTable2 sArrowAnms = {{"C_m02L", "C_m02R"}};
    NameTable2 arrowAnms = sArrowAnms;

    for (s32 i = 0; i < 6; i++) {
        SettingRow *row = &self->rows[i];
        RowInfo *info = &rowInfos[i];
        void *model = operator_new(0x34, 1);

        if (model != NULL) {
            model = Model_ctorResByName(model, self->res, info->model);
        }
        row->model = model;
        row->pos = &self->paneSets[info->pane].pos;
        texture = G3dResource_GetResTexByName(self->res, info->texture);
        Model_BindTexture(row->model, &texture);
        /* load the animations of the row, all standing still */
        row->anms = (Anm **)operator_new_array(info->anmCount * sizeof(Anm *), 1);
        row->anmCount = info->anmCount;
        for (s32 k = 0; k < row->anmCount; k++) {
            if (i >= 5) {
                arrowAnmName = arrowAnms.names[k];
                Anm *anm = (Anm *)operator_new(0x28, 1);

                if (anm != NULL) {
                    anm = Anm_ctorName(anm, self->res, row->model, 2, arrowAnmName, 1);
                }
                row->anms[k] = anm;
            } else {
                rowAnmName = rowAnms[k];
                Anm *anm = (Anm *)operator_new(0x28, 1);

                if (anm != NULL) {
                    anm = Anm_ctorName(anm, self->res, row->model, rowKinds[k], rowAnmName, 1);
                }
                row->anms[k] = anm;
            }
            Anm_Stop(row->anms[k]);
            Anm_SetRate(row->anms[k], 0.0f);
        }
    }

    /* the picture of the course */
    void *file = MenuData_GetFile(gMenuData, 0);
    void *pictureRes[1];
    pictureRes[0] = operator_new(4, 1);
    if (pictureRes[0] != NULL) {
        pictureRes[0] = G3dResource_ctor(pictureRes[0], file);
    }
    {
        /* place of the course picture from the layout */
        static const NameTable1 sPictureNode = {{"Model617"}};
        NameTable1 pictureNode = sPictureNode;
        ResNode place = NULL;
        char arrowAnmName[0x20];

        memset(arrowAnmName, 0, sizeof(arrowAnmName));
        memcpy(arrowAnmName, pictureNode.names[0], sizeof(arrowAnmName));
        void *courseModel = operator_new(0x34, 1);
        if (courseModel != NULL) {
            courseModel = Model_ctorResByName(courseModel, pictureRes[0], lbl_8025A130);
        }
        self->courseModel = courseModel;
        if (Model_FindNode(self->courseModel, arrowAnmName, &place)) {
            Vec3f *translate = ResNode_GetTranslate(&place);

            self->picturePos.x = translate->x;
            self->picturePos.y = translate->y;
            self->picturePos.z = translate->z;
            if (self->widescreen) {
                self->picturePos.x = (self->picturePos.x - 320.0f) * self->widthScale + 320.0f;
            }
        }
    }
    /* seven course pictures with two animations each */
    const char *pictureModels[7] = {"C_m40", "C_m41", "C_m45", "C_m46", "C_m43", "C_m44", "C_m42"};
    static const s32 sUnused[7] = {0, 0, 1, 1, 0, 1, 0};
    static const NameTable2 sPictureAnms = {{"m38_01", "m38_02"}};
    NameTable2 pictureAnms = sPictureAnms;
    s32 pictureKinds[2] = {2, 2};
    for (s32 i = 0; i < 7; i++) {
        void *model = operator_new(0x34, 1);

        if (model != NULL) {
            model = Model_ctorResByName(model, pictureRes[0], pictureModels[i]);
        }
        self->pictures[i] = model;
        Model_ClearOutlineIds(self->pictures[i]);
    }
    for (s32 i = 0; i < 7; i++) {
        for (s32 k = 0; k < 2; k++) {
            s32 no = i * 2 + k;
            Anm *anm = (Anm *)operator_new(0x28, 1);

            if (anm != NULL) {
                anm = Anm_ctorName(anm, pictureRes[0], self->pictures[i], pictureKinds[k], pictureAnms.names[k], 1);
            }
            self->anms[no] = anm;
            Anm_SetRate(self->anms[no], 0.0f);
        }
    }

    /* button help and three NEW marks (course, music, music title) */
    CButtonGuide *guide = (CButtonGuide *)operator_new(sizeof(CButtonGuide), 1);
    if (guide != NULL) {
        guide = CButtonGuide_ctor(guide, 0, gMenuData);
    }
    self->buttonGuide = guide;
    CButtonGuide_SetPos(self->buttonGuide, &self->paneSets[0].pos);
    CButtonGuide_SetWide(self->buttonGuide, g_graphics->widescreen);
    for (s32 i = 0; i < 3; i++) {
        CNewMark *mark = (CNewMark *)operator_new(0x34, 1);

        if (mark != NULL) {
            mark = CNewMark_ctor(mark, gMenuData);
        }
        self->newMarks[i] = mark;
    }
    if (pictureRes[0] != NULL) {
        G3dResource_dtor(pictureRes[0], 1);
    }

    /* cursor on the first row; animation 2 for the others, 0 for the chosen row */
    self->row = 0;
    for (s32 i = 0; i < 5; i++) {
        SettingRow_Play(self, i, 2);
    }
    SettingRow_Play(self, self->row, 0);
    /* the arrows stand at the value of the chosen row */
    self->rows[5].pos = &self->paneSets[(u8)self->row + 5].pos;

    /* text ids (file, group, index): help lines, titles, then the values: rules from 11, courses from 13, laps from 26, music from 30 */
    TextId textIds[40] = {
        {15, 0, 1350},
        {15, 0, 6008},
        {15, 0, 3016},
        {15, 0, 3031},
        {15, 0, 6006},
        {15, 0, 6009},
        {15, 0, 1375},
        {15, 0, 1377},
        {15, 1, 1330},
        {19, 0, 3075},
        {15, 0, 1373},
        {15, 1, 1286},
        {15, 1, 1287},
        {15, 1, 1000},
        {15, 1, 1001},
        {15, 1, 1002},
        {15, 1, 1003},
        {15, 1, 1004},
        {15, 1, 1005},
        {15, 1, 1006},
        {15, 1, 1007},
        {15, 1, 1008},
        {15, 1, 1009},
        {15, 1, 1010},
        {15, 1, 1011},
        {15, 1, 1012},
        {15, 2, 1326},
        {15, 0, 1537},
        {15, 0, 1550},
        {15, 0, 1479},
        {26, 0, 3009},
        {26, 0, 3011},
        {26, 0, 3013},
        {26, 0, 3054},
        {26, 0, 3058},
        {26, 0, 3063},
        {26, 0, 3065},
        {26, 0, 3069},
        {26, 0, 3071},
        {26, 0, 3072},
    };
    for (s32 i = 0; i < 40; i++) {
        self->texts[i] = TextData_GetText(gTextData, textIds[i].file, textIds[i].group, textIds[i].index);
    }
    memset(self->cursor, 0, sizeof(self->cursor));
    MenuData_SetTitle(gMenuData, self->texts[0]);
    MenuData_SetHelpText(gMenuData, self->texts[1]);

    memset(self->isNewCourse, 0, sizeof(self->isNewCourse));
    memset(self->isCourseOpen, 0, sizeof(self->isCourseOpen));
    /* which of the 13 courses are open or new (one bit per course) */
    SaveSlot *slot = GameData_GetActiveSlot(gGameData);
    for (s32 i = 0; i < 13; i++) {
        if (slot->openCourses & (1 << lbl_80274724[i])) {
            self->isCourseOpen[i] = 1;
        }
        if (slot->newCourses & (1 << lbl_80274724[i])) {
            self->isNewCourse[i] = 1;
        }
    }
    /* start with the first course that is open */
    s32 course = self->cursor[1];
    for (s32 i = 0; i < 13; i++) {
        if (self->isCourseOpen[course]) {
            break;
        }
        course++;
        if (course >= 13) {
            course = 0;
        }
    }
    self->cursor[1] = course;
    /* the course is shown now: clear its NEW bit in the save file */
    if (self->isNewCourse[course]) {
        u32 mask = 1 << lbl_80274724[course];

        mask = ~mask;
        slot->newCourses &= mask;
        gGameData->isChanged = 1;
    }

    /* the music row only exists when this unlock flag is set */
    if (GameData_CheckFlag880(gGameData, 0x2000000)) {
        self->bgmEnabled = 1;
        memset(self->isNewBgm, 0, sizeof(self->isNewBgm));
        SaveSlot *slot = GameData_GetActiveSlot(gGameData);
        u32 bit = 1;
        for (s32 i = 0; i < 4; i++, bit <<= 1) {
            if (slot->newBgms & bit) {
                self->isNewBgm[i] = 1;
            }
        }
        /* entry 3 (bit 8) is the NEW mark at the title of the music row; its bit is cleared now */
        if (self->isNewBgm[3]) {
            slot->newBgms &= ~8;
            gGameData->isChanged = 1;
        }
        /* number of music choices; the three checks after it do nothing with the result */
        lbl_80274710[3] = 10;
        GameData_CheckFlag880(gGameData, 0x1000000);
        GameData_CheckFlag880(gGameData, 0x4000000);
        GameData_CheckFlag880(gGameData, 0x8000000);
    } else {
        self->bgmEnabled = 0;
    }
    return 1;
}
}
#pragma cplusplus reset
