/* game/menu/matchup_match_up_race_settings__800FA04C.c: CMatchUpRaceSettings_Exec. Belongs to game/menu/matchup_match_up_race_settings.c, kept apart because its declarations differ from its neighbours'. */
/* 800FA04C size 0x810 proven: up/down row +17c, left/right value +180[row] */
#include "wb/menu.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma inline_depth(8)
#pragma always_inline on
extern "C" {
typedef struct TextPaneSet {
    Vec3f pos;
    void *panes;
    u32 count;                  /* 0x10 */
} TextPaneSet;

typedef struct SettingRow {
    void *model;
    Vec3f *pos;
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
    Vec3f picturePos;            /* 0xC4 */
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

typedef struct SaveSlot {
    u8 unk0[0x9B4];
    u32 newCourses;             /* 0x9B4 one bit for each course */
    u8 unk9B8[0x10];
    u32 newBgms;                /* 0x9C8 */
} SaveSlot;

typedef struct GameData {
    u8 unk0[0x7B35];
    u8 isChanged;               /* 0x7B35 */
} GameData;

extern GameData *gGameData;
extern void *gMenuData;
extern void *g_padManager;
extern void *gSoundManager;
extern const f32 lbl_803B2FA8;        /* volume of the system sounds */
extern s32 lbl_80274710[5];     /* number of values of each row */
extern s32 lbl_80274724[13];    /* numbers of the courses in the save data */
static const s32 sCourseBgm[13] = {0, 1, 2, 3, 4, 5, 6, 0, 1, 2, 3, 4, 5};
s32 Pad_IsRepeatAny(void *self, u32 buttons);
s32 Pad_IsTrigAny(void *self, u32 buttons);
void SoundManager_Play(void *self, u32 soundId, void **handle, s32 speaker, s32 fadeFrames, f32 volume, f32 pitch);
s32 GameData_CheckFlag880(GameData *self, s32 flag);
SaveSlot *GameData_GetActiveSlot(GameData *self);
void MenuData_SetHelpText(void *self, const char *text);
void Anm_Restart(void *anm);
void *Anm_GetObj(void *anm);
void Model_SetAnim(void *model, void *obj);

static inline void PlaySystemSound(u32 soundId) {
    SoundManager_Play(gSoundManager, soundId, NULL, 0, 0, lbl_803B2FA8, 1.0f);
}

static inline void GameData_ClearNewCourse(GameData *self, s32 course) {
    u32 mask = 1 << course;

    mask = ~mask;
    GameData_GetActiveSlot(self)->newCourses &= mask;
    gGameData->isChanged = 1;
}

static inline void GameData_ClearNewBgm(GameData *self, s32 bgm) {
    u32 mask = 1 << bgm;

    mask = ~mask;
    GameData_GetActiveSlot(self)->newBgms &= mask;
    gGameData->isChanged = 1;
}

static inline void MoveMarker(RaceSettings *self, u8 row, u8 oldRow) {
    SettingRow *item;

    self->rows[5].pos = &self->paneSets[row + 5].pos;
    item = &self->rows[row];
    Anm_Restart(item->anms[0]);
    Model_SetAnim(item->model, Anm_GetObj(item->anms[0]));
    Anm_Restart(item->anms[1]);
    Model_SetAnim(item->model, Anm_GetObj(item->anms[1]));
    item = &self->rows[oldRow];
    Anm_Restart(item->anms[2]);
    Model_SetAnim(item->model, Anm_GetObj(item->anms[2]));
    Anm_Restart(item->anms[3]);
    Model_SetAnim(item->model, Anm_GetObj(item->anms[3]));
}

/* puts the marker on a row; arrow is 0 for left, 1 for right, 0xFF for none */
static inline void SetMarker(RaceSettings *self, u8 row, u8 arrow) {
    if (arrow != 0xFF) {
        Anm_Restart(self->rows[5].anms[arrow]);
        Model_SetAnim(self->rows[5].model, Anm_GetObj(self->rows[5].anms[arrow]));
    }
    self->rows[5].pos = &self->paneSets[row + 5].pos;
}

/* returns 0 when the menu ends */
s32 CMatchUpRaceSettings_Exec(RaceSettings *self) {
    void *pads = g_padManager;
    s32 oldRow = self->row;
    s32 oldValue = self->cursor[self->row];
    s32 arrow = 0;

    if (Pad_IsRepeatAny(pads, 4)) {
        self->row++;
        if (self->row == 3 && !self->bgmEnabled) {
            self->row++;
        }
        PlaySystemSound(1275);
    } else if (Pad_IsRepeatAny(pads, 8)) {
        self->row--;
        if (self->row == 3 && !self->bgmEnabled) {
            self->row--;
        }
        PlaySystemSound(1275);
    } else if (Pad_IsRepeatAny(pads, 1)) {
        self->cursor[self->row]--;
        if (self->row == 0) {
        } else if (self->row == 1) {
            s32 course = self->cursor[self->row];
            s32 n;

            if (course < 0) {
                course = 12;
            }
            for (n = 0; n < 13; n++) {
                if (self->isCourseOpen[course]) {
                    break;
                }
                course--;
                if (course >= 13) {
                    course = 0;
                } else if (course < 0) {
                    course = 12;
                }
            }
            self->cursor[self->row] = course;
            if (self->bgmEnabled) {
                self->cursor[3] = sCourseBgm[course];
            }
            if (self->isNewCourse[self->cursor[self->row]]) {
                GameData_ClearNewCourse(gGameData, lbl_80274724[self->cursor[self->row]]);
            }
        } else if (self->row == 2) {
            if (self->cursor[self->row] < 0) {
                self->cursor[self->row] = 2;
            }
        } else if (self->row == 3) {
            s32 bgm = self->cursor[self->row];
            s32 n_2;

            if (bgm >= 10) {
                bgm = 0;
            } else if (bgm < 0) {
                bgm = 9;
            }
            for (n_2 = 0; n_2 < 11; n_2++) {
                if (bgm == 7) {
                    if (!GameData_CheckFlag880(gGameData, 0x1000000)) {
                        goto next1;
                    }
                } else if (bgm == 8) {
                    if (!GameData_CheckFlag880(gGameData, 0x4000000)) {
                        goto next1;
                    }
                } else if (bgm == 9) {
                    if (!GameData_CheckFlag880(gGameData, 0x8000000)) {
                        goto next1;
                    }
                }
                break;
            next1:
                bgm--;
                if (bgm >= 10) {
                    bgm = 0;
                } else if (bgm < 0) {
                    bgm = 9;
                }
            }
            self->cursor[self->row] = bgm;
        }
        if (self->row < 4) {
            arrow = 0;
            PlaySystemSound(1275);
        }
    } else if (Pad_IsRepeatAny(pads, 2)) {
        self->cursor[self->row]++;
        if (self->row == 0) {
        } else if (self->row == 1) {
            s32 course_2 = self->cursor[self->row];
            s32 n_3;

            if (course_2 >= 13) {
                course_2 = 0;
            }
            for (n_3 = 0; n_3 < 13; n_3++) {
                if (self->isCourseOpen[course_2]) {
                    break;
                }
                course_2++;
                if (course_2 >= 13) {
                    course_2 = 0;
                } else if (course_2 < 0) {
                    course_2 = 12;
                }
            }
            self->cursor[self->row] = course_2;
            if (self->bgmEnabled) {
                self->cursor[3] = sCourseBgm[course_2];
            }
            if (self->isNewCourse[self->cursor[self->row]]) {
                GameData_ClearNewCourse(gGameData, lbl_80274724[self->cursor[self->row]]);
            }
        } else if (self->row == 2) {
            if (self->cursor[self->row] > 2) {
                self->cursor[self->row] = 0;
            }
        } else if (self->row == 3) {
            s32 bgm_2 = self->cursor[self->row];
            s32 n_4;

            if (bgm_2 >= 10) {
                bgm_2 = 0;
            } else if (bgm_2 < 0) {
                bgm_2 = 9;
            }
            for (n_4 = 0; n_4 < 11; n_4++) {
                if (bgm_2 == 7) {
                    if (!GameData_CheckFlag880(gGameData, 0x1000000)) {
                        goto next2;
                    }
                } else if (bgm_2 == 8) {
                    if (!GameData_CheckFlag880(gGameData, 0x4000000)) {
                        goto next2;
                    }
                } else if (bgm_2 == 9) {
                    if (!GameData_CheckFlag880(gGameData, 0x8000000)) {
                        goto next2;
                    }
                }
                break;
            next2:
                bgm_2++;
                if (bgm_2 >= 10) {
                    bgm_2 = 0;
                } else if (bgm_2 < 0) {
                    bgm_2 = 9;
                }
            }
            self->cursor[self->row] = bgm_2;
        }
        if (self->row < 4) {
            arrow = 1;
            PlaySystemSound(1275);
        }
    } else if (Pad_IsTrigAny(pads, 0x800)) {
        if (self->row == 4) {
            self->isAccepted = 1;
            PlaySystemSound(1276);
            return 0;
        }
    } else if (Pad_IsTrigAny(pads, 0x400)) {
        self->isAccepted = 0;
        PlaySystemSound(1273);
        return 0;
    }

    if (oldRow != self->row) {
        if (self->row < 0) {
            self->row = 4;
        } else if (self->row >= 5) {
            self->row = 0;
        }
        MoveMarker(self, self->row, oldRow);
        MenuData_SetHelpText(gMenuData, self->texts[self->row + 1]);
    } else if (oldValue != self->cursor[self->row]) {
        if (self->cursor[self->row] >= lbl_80274710[self->row]) {
            self->cursor[self->row] = 0;
        } else if (self->cursor[self->row] < 0) {
            self->cursor[self->row] = lbl_80274710[self->row] - 1;
        }
        if (self->row == 3 && self->cursor[self->row] >= 7 && self->isNewBgm[self->cursor[self->row] - 7]) {
            GameData_ClearNewBgm(gGameData, self->cursor[self->row] - 7);
        }
        SetMarker(self, self->row, arrow);
    }
    return 1;
}
}
#pragma cplusplus reset
