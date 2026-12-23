/* game/menu/story_gp_inter_task__800F1D6C.c: CGPInterView_Draw. Belongs to game/menu/story_gp_inter_task.c, kept apart because its declarations differ from its neighbours'. */
/* 800F1D6C size 0x424 proven: models, menu text and save values */
#include "wb/menu.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#pragma use_lmw_stmw off
#define WB_VEC3_REVERSED
#include "wb/nw4r_vec3.h"

typedef struct Mtx34 {
    f32 m[3][4];
} Mtx34;

typedef struct GraphicsSystem {
    /* 0x00 */ u8 unk0[0x18];
    /* 0x18 */ u8 widescreen;
} GraphicsSystem;


typedef struct CGPInterView {
    /* 0x000 */ CTextPaneSet *paneSets;  /* title, info */
    /* 0x004 */ void *models[13];        /* 5 to 11 one per course, 12 the NEW mark */
    /* 0x038 */ void *layoutModels[13];
    /* 0x06C */ void *anims[6];
    /* 0x084 */ void *newAnim;
    /* 0x088 */ void *res;
    /* 0x08C */ VEC3 modelPos[12];
    /* 0x11C */ VEC3 guidePos;
    /* 0x128 */ u8 unk128[8];
    /* 0x130 */ s32 isIdle[3];
    /* 0x13C */ s32 cursor;
    /* 0x140 */ s32 visible;
    /* 0x144 */ VEC3 textPos[6];
    /* 0x18C */ VEC3 textSize[6];
    /* 0x1D4 */ s32 fontSize[6];
    /* 0x1EC */ s32 textAlign[6];        /* 0 left, 2 centre */
    /* 0x204 */ const char *texts[6];
    /* 0x21C */ CButtonGuide *guide;
    /* 0x220 */ f32 widthScale;          /* 0.75 in widescreen */
    /* 0x224 */ const char *titles[19];  /* one per race; the last one stands before the ranks */
    /* 0x270 */ const char *courseNames[13];
} CGPInterView;

typedef struct PaneNames {
    const char *names[2];
} PaneNames;

typedef struct CoursePaneName {
    const char *name;
} CoursePaneName;

typedef struct SaveSlot {
    /* 0x000 */ u8 unk0[0x918];
    /* 0x918 */ s16 raceNo[36];     /* per grand prix */
    /* 0x960 */ s16 ranks[4][5];    /* per grand prix and race, from 0 */
} SaveSlot;

/* a text of the game: file, group and place */
typedef struct TextRef {
    s32 file;
    s32 group;
    s32 index;
} TextRef;

/* the text tables of CGPInterView_Create, which stand before the tables of this function in the original file */
extern const TextRef sTitleTexts[19] = {
    {10, 0, 1060}, {10, 0, 1061}, {10, 0, 1062}, {10, 0, 1063},
    {10, 0, 1055}, {10, 0, 1056}, {10, 0, 1057}, {10, 0, 1058},
    {10, 0, 1059}, {10, 0, 1050}, {10, 0, 1051}, {10, 0, 1052},
    {10, 0, 1053}, {10, 0, 1054}, {10, 0, 1046}, {10, 0, 1047},
    {10, 0, 1048}, {10, 0, 1049}, {19, 0, 7936},
};
extern const TextRef sCourseNameTexts[13] = {
    {6, 0, 1000}, {6, 0, 1001}, {6, 0, 1002}, {6, 0, 1003},
    {6, 0, 1004}, {6, 0, 1005}, {6, 0, 1006}, {6, 0, 1007},
    {6, 0, 1008}, {6, 0, 1009}, {6, 0, 1010}, {6, 0, 1011},
    {6, 0, 1012},
};
extern const char lbl_802593B0[]; /* "H5200", then "%d" at 6, "%s" at 9, "-" at 0xC, "%s %s/%s/%s/%s" at 0xE, "%s %s/%s/%s/%s/%s" at 0x1D */
extern s32 lbl_80273C00[5][5];    /* picture of the course */
extern s32 lbl_80273C64[5][5];    /* name of the course */


extern "C" {
extern void *gGameData;
extern void *gFontMgr;

SaveSlot *GameData_GetActiveSlot(void *self);
s32 GameData_GetGrandPrix(void *self);
void *Mtx34_ctor(Mtx34 *self);
void Mtx34_dtor(Mtx34 *self, s32 flag);
void Mtx34_SetTrans(Mtx34 *mtx, const VEC3 *trans);
void Mtx34_Scale(Mtx34 *mtx, const VEC3 &scale);
void Model_DrawMtx(void *model, void *layer, Mtx34 *mtx, void *color);
CTextPane *CTextPaneSet_FindPane(CTextPaneSet *self, const char *name);
f32 CTextPane_DrawText(CTextPane *self, const char *text, s32 wrap, u32 color);
f32 FontMgr_Print(void *self, s32 wrap, f32 x, f32 y, f32 width, u32 color, s32 fontKind, const char *text);
f32 FontMgr_PrintAligned(void *self, s32 wrap, f32 left, f32 y, f32 right, f32 width, u32 color, s32 fontKind, const char *text);
void CButtonGuide_Draw(CButtonGuide *self);
int sprintf(char *dst, const char *format, ...);

/* Draws the Intermission menu between two races of a Grand Prix: the menu lines, the picture and name of the
 * next course, the title of the race and the ranks reached so far. layer is the scene layer that the models are
 * added to. */
void CGPInterView_Draw(CGPInterView *self, void *layer) {
    /* 1 = show the NEW mark; row = Grand Prix, column = race number */
    s32 isNewCourse[5][5] = {
        {0, 0, 0, 0, 0},
        {0, 0, 1, 1, 0},
        {1, 0, 0, 1, 0},
        {0, 0, 1, 0, 0},
        {0, 0, 0, 0, 0},
    };
    /* the strings are statics so that they come after isNewCourse in .rodata */
    static const char sCourseNamePane[] = "font_18_C_a1";
    static const char sTitlePane[] = "font_18_L_a";
    static const char sRankPane[] = "font_18_L_b";
    static const PaneNames sPaneNames = {{sTitlePane, sRankPane}};
    /* where the player is in the cup */
    SaveSlot *slot = GameData_GetActiveSlot(gGameData);
    s32 grandPrix = GameData_GetGrandPrix(gGameData);
    s32 raceNo = slot->raceNo[grandPrix];

    if (self->visible) {
        /* pictures 0-4 are fixed; number 5 is replaced by the picture of the next course */
        for (s32 i = 0; i < 6; i++) {
            Mtx34 mtx;

            Mtx34_ctor(&mtx);
            Mtx34_SetTrans(&mtx, &self->modelPos[i]);
            Mtx34_Scale(&mtx, VEC3(self->widthScale, 1.0f, 1.0f));
            if (i == 5) {
                /* picture and name of the next course from two tables */
                CoursePaneName pane = {sCourseNamePane};

                Model_DrawMtx(self->models[i + lbl_80273C00[grandPrix][raceNo]], layer, &mtx, NULL);
                CTextPane_DrawText(CTextPaneSet_FindPane(&self->paneSets[1], pane.name), self->courseNames[lbl_80273C64[grandPrix][raceNo]], 0, -1);
            } else {
                Model_DrawMtx(self->models[i], layer, &mtx, NULL);
            }
            Mtx34_dtor(&mtx, -1);
        }
    }
    Mtx34 mtx;

    Mtx34_ctor(&mtx);
    Mtx34_SetTrans(&mtx, &self->modelPos[5]);
    Mtx34_Scale(&mtx, VEC3(self->widthScale, 1.0f, 1.0f));
    /* NEW mark at the place of the course picture */
    if (isNewCourse[grandPrix][raceNo] == 1) {
        Model_DrawMtx(self->models[12], layer, &mtx, NULL);
    }
    for (s32 i = 0; i < 3; i++) {
        /* menu lines: 0 is left aligned, 2 is centred on the position */
        if (self->textAlign[i] == 0) {
            FontMgr_Print(gFontMgr, 1, self->textPos[i].x, self->textPos[i].z, self->textSize[i].x, -1, self->fontSize[i], self->texts[i]);
        } else if (self->textAlign[i] == 2) {
            f32 width = self->textSize[i].x;
            f32 left = self->textPos[i].x - width / 2.0f;

            FontMgr_PrintAligned(gFontMgr, 0, left, self->textPos[i].z, left + width, width, -1, self->fontSize[i], self->texts[i]);
        }
    }
    PaneNames panes = sPaneNames;
    /* index of the first race title of each cup */
    s32 firstRace[4] = {0, 4, 9, 14};

    CTextPane_DrawText(CTextPaneSet_FindPane(&self->paneSets[0], panes.names[0]), self->titles[raceNo + firstRace[grandPrix]], 0, -1);

    /* number of races in each cup */
    s32 raceCounts[4] = {4, 5, 5, 4};
    s32 raceCount = raceCounts[grandPrix];
    char ranks[8][2];
    char text[0x80];

    for (s32 i = 0; i < raceCount; i++) {
        /* rank for finished races (stored from 0), a placeholder for the others */
        if (i < raceNo) {
            sprintf(ranks[i], lbl_802593B0 + 6, slot->ranks[grandPrix][i] + 1);
        } else {
            sprintf(ranks[i], lbl_802593B0 + 9, lbl_802593B0 + 0xC);
        }
    }
    /* cups with 4 races need a format text with 4 ranks, the others 5 */
    if (grandPrix == 0 || grandPrix == 3) {
        sprintf(text, lbl_802593B0 + 0xE, self->titles[18], ranks[0], ranks[1], ranks[2], ranks[3]);
    } else {
        sprintf(text, lbl_802593B0 + 0x1D, self->titles[18], ranks[0], ranks[1], ranks[2], ranks[3], ranks[4]);
    }
    CTextPane_DrawText(CTextPaneSet_FindPane(&self->paneSets[0], panes.names[1]), text, 0, -1);
    /* button help */
    CButtonGuide_Draw(self->guide);
    Mtx34_dtor(&mtx, -1);
}
}
#pragma cplusplus reset
