/* game/menu/matchup_match_up_race_settings__800FA85C.c: CMatchUpRaceSettings_Draw. Belongs to game/menu/matchup_match_up_race_settings.c, kept apart because its declarations differ from its neighbours'. */
/* 800FA85C size 0x5F0 proven: rows, course picture, texts */
#include "wb/menu.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#define WB_VEC3_REVERSED
#include "wb/nw4r_vec3.h"
extern "C" {

typedef struct TextPaneSet {
    VEC3 pos;
    void *panes;
    u32 count;                  /* 0x10 */
} TextPaneSet;

typedef struct SettingRow {
    void *model;
    VEC3 *pos;
    void **anms;
    s32 anmCount;
} SettingRow;

/* the rules of a match-up race: mode, course, laps, music, start */
typedef struct RaceSettings {
    u8 unk0[8];
    SettingRow rows[6];         /* 0x08 the last is the marker of the row in use */
    TextPaneSet *paneSets;      /* 0x68 */
    void *pictures[7];          /* 0x6C pictures of the courses */
    void *courseModel;          /* 0x88 */
    void *anms[14];             /* 0x8C */
    VEC3 picturePos;            /* 0xC4 */
    const char *texts[43];      /* 0xD0 */
    s32 row;                    /* 0x17C */
    s32 cursor[4];              /* 0x180 chosen value of each row */
    u8 unk190[0xC];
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
    u8 isNewBgm[3];             /* 0x1D6 */
    u8 hasNewBgm;               /* 0x1D9 */
} RaceSettings;

typedef struct Mtx34 { f32 m[3][4]; } Mtx34;
extern void *gMenuData;
extern void *g_sceneManager;
extern VEC3 lbl_802A6CF0;       /* from a row to its "new" mark */
extern VEC3 lbl_802A6CFC;       /* the same for the arrow of the music */
/* stand-in with the size of the constants that the functions before this one leave in .rodata */
#pragma readonly_strings on
extern const u8 sEarlierConstants[];
const u8 sEarlierConstants[0x388] = {1};

void MenuData_Draw(void *self);
void *SceneManager_GetLayer(void *self, s32 layer);
void Mtx34_ctor(Mtx34 *self);
void Mtx34_dtor(Mtx34 *self, s32 mode);
void Mtx34_SetTrans(Mtx34 *self, const VEC3 *pos);
void Mtx34_Scale(Mtx34 *self, const VEC3 &scale);
void Model_DrawMtx(void *self, void *layer, Mtx34 *mtx, const VEC3 *scale);
void *CTextPaneSet_FindPane(TextPaneSet *self, const char *name);
f32 CTextPane_DrawText(void *self, const char *text, s32 wrap, u32 color);
void CButtonGuide_Draw(CButtonGuide *self);
void CNewMark_SetPos(CNewMark *self, const VEC3 *pos);
void CNewMark_Draw(CNewMark *self);
extern const char lbl_8025A130[]; /* "C6000", then "font_18_C_a_4" at +6 */

/* Draws the race settings screen: frame, rows with arrows, picture of the chosen course, titles and values,
 * button help and NEW marks. The music row is left out until it has been unlocked. */
void CMatchUpRaceSettings_Draw(RaceSettings *self) {
    MenuData_Draw(gMenuData);

    void *layer = SceneManager_GetLayer(g_sceneManager, 18);
    Mtx34 mtx;

    Mtx34_ctor(&mtx);
    for (s32 i = 0; i < 6; i++) {
        SettingRow *row = &self->rows[i];

        /* entry 5 is the pair of arrows; the last row has no value to change */
        if (i == 5 && self->row == 4) {
            continue;
        }
        if (row->pos != NULL) {
            VEC3 pos = *row->pos;

            if (self->widescreen) {
                /* move towards the middle of the screen (x = 320) */
                pos.x = (pos.x - 320.0f) * self->widthScale + 320.0f;
            }
            Mtx34_SetTrans(&mtx, &pos);
            Mtx34_Scale(&mtx, VEC3(self->widthScale, 1.0f, 1.0f));
            /* row 3 is the music */
            if (i == 3) {
                if (self->bgmEnabled) {
                    Model_DrawMtx(row->model, layer, &mtx, NULL);
                }
            } else {
                Model_DrawMtx(row->model, layer, &mtx, NULL);
            }
        }
    }

    /* 13 course choices share seven pictures */
    s32 pictureIds[13] = {0, 1, 2, 3, 4, 5, 6, 0, 1, 2, 3, 4, 5};
    Mtx34_SetTrans(&mtx, &self->picturePos);
    Mtx34_Scale(&mtx, VEC3(self->widthScale, 1.0f, 1.0f));
    Model_DrawMtx(self->pictures[pictureIds[self->cursor[1]]], layer, &mtx, NULL);

    /* titles of the four settings (texts 6-9) */
    const char *titlePanes[5] = {"font_18_L_a", "font_18_L_a_1", "font_18_L_a_2", "font_18_L_a_3", "font_18_L_a_4"};
    s32 j;
    s32 i;
    for (j = 0, i = 6; i < 10; i++, j++) {
        if (i == 9) {
            if (self->bgmEnabled) {
                CTextPane_DrawText(CTextPaneSet_FindPane(&self->paneSets[j + 1], titlePanes[j]), self->texts[j + 6], 0, 0xFFFFFFFF);
            }
        } else {
            CTextPane_DrawText(CTextPaneSet_FindPane(&self->paneSets[j + 1], titlePanes[j]), self->texts[j + 6], 0, 0xFFFFFFFF);
        }
    }

    /* chosen values; firstTexts is where the value names of each setting begin */
    const char *valuePanes[4] = {"font_18_C_a", "font_18_C_a_1", "font_18_C_a_2", "font_18_C_a_3"};
    s32 firstTexts[4] = {11, 13, 26, 30};
    for (j = 0, i = 6; i < 10; i++, j++) {
        if (i == 9) {
            if (self->bgmEnabled) {
                CTextPane_DrawText(CTextPaneSet_FindPane(&self->paneSets[j + 5], valuePanes[j]),
                                   self->texts[firstTexts[j] + self->cursor[j]], 0, 0xFFFFFFFF);
            }
        } else {
            CTextPane_DrawText(CTextPaneSet_FindPane(&self->paneSets[j + 5], valuePanes[j]),
                               self->texts[firstTexts[j] + self->cursor[j]], 0, 0xFFFFFFFF);
        }
    }
    /* label of the last row */
    CTextPane_DrawText(CTextPaneSet_FindPane(&self->paneSets[9], lbl_8025A130 + 6), self->texts[10], 0, 0xFFFFFFFF);
    CButtonGuide_Draw(self->buttonGuide);

    /* NEW mark next to the course */
    if (self->isNewCourse[self->cursor[1]] && self->rows[1].pos != NULL) {
        VEC3 pos = *self->rows[1].pos;

        if (self->widescreen) {
            pos.x = (pos.x - 320.0f) * self->widthScale + 320.0f;
        }
        pos += lbl_802A6CF0;
        CNewMark_SetPos(self->newMarks[0], &pos);
        CNewMark_Draw(self->newMarks[0]);
    }
    if (self->bgmEnabled) {
        /* NEW mark next to the music; only choices 7 and up can be new */
        if (self->cursor[3] >= 7 && self->isNewBgm[self->cursor[3] - 7] && self->rows[3].pos != NULL) {
            VEC3 pos = *self->rows[3].pos;

            if (self->widescreen) {
                pos.x = (pos.x - 320.0f) * self->widthScale + 320.0f;
            }
            pos += lbl_802A6CF0;
            CNewMark_SetPos(self->newMarks[1], &pos);
            CNewMark_Draw(self->newMarks[1]);
        }
        /* NEW mark next to the title of the music row */
        if (self->hasNewBgm) {
            VEC3 *basePos = &self->paneSets[4].pos;

            if (basePos != NULL) {
                VEC3 pos = *basePos;

                if (self->widescreen) {
                    pos.x = (pos.x - 320.0f) * self->widthScale + 320.0f;
                }
                pos += lbl_802A6CFC;
                CNewMark_SetPos(self->newMarks[2], &pos);
                CNewMark_Draw(self->newMarks[2]);
            }
        }
    }
    Mtx34_dtor(&mtx, -1);
}
}
#pragma cplusplus reset
