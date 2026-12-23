/* game/story/story_scriptresource__800A2C64.c: ScriptResource_Request. Belongs to game/story/story_scriptresource.c, kept apart because its declarations differ from its neighbours'. */
/* 800A2C64 size 0x1FC tested: starts the async load for id and type 0 chr, 1 bg | live: memory of the resource object and off/on in the story talk */
#include "wb/story.h"

#pragma use_lmw_stmw on
#pragma readonly_strings on /* the names are in .rodata, the tables in .data */
typedef struct ScriptChrInfo {
    char *name; /* 0x0 */
    char *file; /* 0x4 */
    char *faceAnmName;    /* 0x8 */
    s8 faceFrame[18];     /* 0xC */
    char *visAnmName[18]; /* 0x20 */
    u8 hasSpecialAnm;     /* 0x68 */
} ScriptChrInfo;

typedef struct ScriptBgFile {
    char *name; /* 0x0 */
    char *file; /* 0x4 */
} ScriptBgFile;

/* file and animation names of the 21 characters; faceFrame -1: the face does not exist */
static ScriptChrInfo sScriptChrInfo[21] = {
    {"evc01", "/story_hudo.brres", "evc01_f",
     {0, 1, 2, 3, -1, -1, -1, -1, -1, -1, -1, -1, -1, 4, -1, -1, -1, -1}},
    {"evc02", "/story_jack.brres", "evc02_f",
     {0, 1, 3, 4, -1, -1, 5, -1, -1, 2, -1, -1, -1, -1, -1, -1, -1, -1}},
    {"evc03", "/story_izayoi.brres", "evc03_f",
     {0, 1, 2, 3, -1, -1, -1, -1, 5, -1, -1, -1, -1, 4, -1, -1, -1, -1},
     {"evc03_f0_Indwait", "evc03_f1_Indwait", "evc03_f2_Indwait", "evc03_f3_Indwait", NULL, NULL, NULL, NULL,
      "evc03_f5_Indwait", NULL, NULL, NULL, NULL, "evc03_f4_Indwait"},
     1},
    {"evc04", "/story_syanron.brres", "evc04_f",
     {0, 1, 2, 3, -1, -1, -1, -1, 4, -1, -1, -1, -1, -1, -1, -1, -1, -1},
     {"evc04_f0_Indwait", "evc04_f1_Indwait", "evc04_f2_Indwait", "evc04_f3_Indwait", NULL, NULL, NULL, NULL,
      "evc04_f4_Indwait"},
     1},
    {"evc05", "/story_kouryu.brres", "evc05_f",
     {0, 1, 3, 2, -1, -1, -1, 4, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1},
     {"evc05_f0_Indwait", "evc05_f1_Indwait", "evc05_f3_Indwait", "evc05_f2_Indwait", NULL, NULL, NULL, "evc05_f4_Indwait"},
     1},
    {"evc06", "/story_rally.brres", "evc06_f",
     {0, 1, 2, 3, 4, 5, 6, 7, 8, -1, -1, -1, -1, -1, -1, -1, -1, -1},
     {"evc06_f0_Indwait", "evc06_f1_Indwait", "evc06_f2_Indwait", "evc06_f3_Indwait", "evc06_f4_Indwait", "evc06_f5_Indwait", "evc06_f6_Indwait", "evc06_f7_Indwait",
      "evc06_f8_Indwait"},
     1},
    {"evc07", "/story_yanagi.brres", "evc07_f",
     {0, 1, 2, 3, -1, -1, -1, -1, 4, -1, -1, -1, -1, -1, -1, -1, -1, -1}},
    {"evc08", "/story_godowin.brres", "evc08_f",
     {0, 1, 2, 3, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1}},
    {"evc09", "/story_yeager.brres", "evc09_f",
     {0, -1, -1, 2, -1, -1, -1, -1, -1, -1, 1, -1, 3, -1, -1, -1, -1, -1}},
    {"evc10", "/story_sagiri.brres", "evc10_f",
     {0, 1, -1, 2, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, 3, -1}},
    {"evc11", "/story_akutu.brres", "evc11_f",
     {-1, 0, -1, 1, -1, -1, -1, -1, -1, -1, -1, 2, -1, -1, -1, -1, -1, -1},
     {NULL, "evc11_f0_Indwait", NULL, "evc11_f1_Indwait", NULL, NULL, NULL, NULL,
      NULL, NULL, NULL, "evc11_f2_Indwait"},
     1},
    {"evc12", "/story_usio.brres", "evc12_f",
     {0, -1, 2, 3, -1, -1, 4, -1, -1, -1, 1, -1, -1, -1, -1, -1, -1, -1}},
    {"evc13", "/story_bomber.brres", "evc13_f",
     {0, 1, 2, 3, -1, -1, 4, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1}},
    {"evc14", "/story_enjo.brres", "evc14_f",
     {0, -1, 2, 3, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, 1, -1, -1, -1}},
    {"evc15", "/story_takatu.brres", "evc15_f",
     {0, -1, 2, 3, -1, -1, -1, -1, -1, 1, -1, -1, -1, -1, -1, -1, -1, -1},
     {"evc15_f0_Indwait", NULL, "evc15_f2_Indwait", "evc15_f3_Indwait", NULL, NULL, NULL, NULL,
      NULL, "evc15_f1_Indwait"},
     1},
    {"evc16", "/story_himuro.brres", "evc16_f",
     {0, 1, 2, 3, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, 4, -1, -1},
     {"evc16_f0_Indwait", "evc16_f1_Indwait", "evc16_f2_Indwait", "evc16_f3_Indwait", NULL, NULL, NULL, NULL,
      NULL, NULL, NULL, NULL, NULL, NULL, NULL, "evc16_f4_Indwait"},
     1},
    {"evc17", "/story_jiru.brres", "evc17_f",
     {0, 1, 3, 4, -1, -1, 5, -1, -1, 2, -1, -1, -1, -1, -1, -1, -1, -1}},
    {"evc18", "/story_divine.brres", "evc18_f",
     {0, 1, -1, 2, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1},
     {"evc18_f0_Indwait", "evc18_f1_Indwait"},
     1},
    {"evc19", "/story_mc.brres", "evc19_f",
     {-1, 0, -1, 1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1}},
    {"evc20", "/story_zoku.brres", "evc20_f",
     {-1, -1, 2, 3, -1, -1, -1, -1, -1, 1, 0, -1, -1, -1, -1, -1, -1, -1}},
    {"evc21", "/story_security.brres", "evc21_f",
     {0, 1, 2, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1}},
};

static ScriptBgFile sScriptBgInfo[14] = {
    {"v03", "/story_bg.brres"},
    {"evbg02", "/saterait_A.brres"},
    {"evbg01", "/azito.brres"},
    {"evbg04", "/city_wangan_A.brres"},
    {"evbg09", "/prison.brres"},
    {"evbg10", "/pipe.brres"},
    {"evbg06", "/city_center_A.brres"},
    {"evbg08", "/city_kougai.brres"},
    {"evbg11", "/stagam_A.brres"},
    {"evbg03", "/sateraito_B.brres"},
    {"evbg05", "/city_wangan_B.brres"},
    {"evbg07", "/city_center_B.brres"},
    {"evbg12", "/stagam_B.brres"},
    {"evbg14", "/sold_ver.brres"},
};

static ScriptBgFile sScriptBgSolidInfo[14] = {
    {NULL, NULL},
    {NULL, NULL},
    {NULL, NULL},
    {"evbg04_v", "/city_wangan_A_sold.brres"},
    {"evbg09_v", "/prison_sold.brres"},
    {NULL, NULL},
    {"evbg06_v", "/city_center_A_sold.brres"},
    {"evbg08_v", "/city_kougai_sold.brres"},
    {NULL, NULL},
    {NULL, NULL},
    {"evbg05_v", "/city_wangan_B_sold.brres"},
    {"evbg07_v", "/city_center_B_sold.brres"},
    {NULL, NULL},
    {NULL, NULL},
};

extern char *lbl_803B12E0; /* script folder */
void *memset(void *dst, s32 value, u32 size);
char *strcpy(char *dst, const char *src);
char *strcat(char *dst, const char *src);
void *operator_new(u32 size, s32 heap);
void *File_ctorPriority(void *self, const char *path, u8 useMEM2, s8 priority);

/* Starts loading the file of a character (kind 0) or of a background with its hologram version (kind 1). A file
 * that is already there is not loaded again. */
s32 ScriptResource_Request(ScriptResource *self, u32 id, s32 kind) {
    char path[0x200];
    void *file;

    memset(path, 0, sizeof(path));
    switch (kind) {
    case 0:
        if (id < 22) {
            /* Path = common folder + file name of the character. */
            self->chrRequested[id] = 1;
            if (self->chrFiles[(u8)id] == NULL) {
                if (sScriptChrInfo[id].file != NULL) {
                    strcpy(path, lbl_803B12E0);
                    strcat(path, sScriptChrInfo[id].file);
                    file = operator_new(0x10C, 1);
                    if (file != NULL) {
                        file = File_ctorPriority(file, path, 1, 1);
                    }
                    self->chrFiles[(u8)id] = file;
                    self->loadCount++;
                    return 1;
                }
            } else {
                return 1;
            }
        }
        break;
    case 1:
        if (id < 14) {
            self->bgRequested[id] = 1;
            /* First the hologram version, if this background has one. */
            if (self->bgSolidFiles[(u8)id] == NULL) {
                if (sScriptBgSolidInfo[(u8)id].file != NULL) {
                    strcpy(path, lbl_803B12E0);
                    strcat(path, sScriptBgSolidInfo[(u8)id].file);
                    file = operator_new(0x10C, 1);
                    if (file != NULL) {
                        file = File_ctorPriority(file, path, 1, 1);
                    }
                    self->bgSolidFiles[(u8)id] = file;
                }
            }
            /* Then the background itself. Only this one is counted in loadCount. */
            if (self->bgFiles[(u8)id] == NULL) {
                if (sScriptBgInfo[(u8)id].file != NULL) {
                    strcpy(path, lbl_803B12E0);
                    strcat(path, sScriptBgInfo[(u8)id].file);
                    file = operator_new(0x10C, 1);
                    if (file != NULL) {
                        file = File_ctorPriority(file, path, 1, 1);
                    }
                    self->bgFiles[(u8)id] = file;
                    self->loadCount++;
                    return 1;
                }
            }
        }
        break;
    }
    return 0;
}
