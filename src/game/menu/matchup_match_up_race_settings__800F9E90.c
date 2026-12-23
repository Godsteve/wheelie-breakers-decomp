/* game/menu/matchup_match_up_race_settings__800F9E90.c: CMatchUpRaceSettings_Release. Belongs to game/menu/matchup_match_up_race_settings.c, kept apart because its declarations differ from its neighbours'. */
/* 800F9E90 size 0x1BC proven: frees models */
#include "wb/menu.h"

typedef struct SettingRow {
    /* 0x0 */ void *model;
    /* 0x4 */ Vec3f *pos;
    /* 0x8 */ void **anms;
    /* 0xC */ s32 anmCount;
} SettingRow;

typedef struct RaceSettings {
    /* 0x0 */ u8 unk0_[0x8];
    /* 0x8 */ SettingRow rows[6];
    /* 0x68 */ CTextPaneSet *paneSets;
    /* 0x6C */ void *models[7];
    /* 0x88 */ void *courseModel;
    /* 0x8C */ void *anms[14];
    /* 0xC4 */ u8 unkC4_[0xDC];
    /* 0x1A0 */ void *res;
    /* 0x1A4 */ void *newMarks[3];
    /* 0x1B0 */ CButtonGuide *buttonGuide;
} RaceSettings;

void *CTextPaneSet_dtor(CTextPaneSet *self, s32 destroy);
void __destroy_new_array(void *array, void *dtor);
void *CButtonGuide_dtor(CButtonGuide *self, s32 destroy);
void *CNewMark_dtor(void *self, s32 destroy);
void operator_delete_array(void *p);

/* Frees everything the race settings screen created: rows with their animations, course pictures, text panes,
 * the resource, button help and NEW marks. The screen object itself stays. */
void CMatchUpRaceSettings_Release(RaceSettings *self) {
    s32 i;
    s32 rowAnmNo;
    s32 pictureNo;
    s32 anmNo;
    s32 markNo;

    /* setting rows; each has its own list of animations */
    for (i = 0; i < 6; i++) {
        SettingRow *row = &self->rows[i];

        if (row->model != NULL) {
            Model_dtor(row->model, 1);
            row->model = NULL;
        }
        for (rowAnmNo = 0; rowAnmNo < row->anmCount; rowAnmNo++) {
            if (row->anms[rowAnmNo] != NULL) {
                Anm_dtor(row->anms[rowAnmNo], 1);
                row->anms[rowAnmNo] = NULL;
            }
        }
        if (row->anms != NULL) {
            operator_delete_array(row->anms);
            row->anms = NULL;
        }
    }
    /* seven course pictures with two animations each */
    for (pictureNo = 0; pictureNo < 7; pictureNo++) {
        if (self->models[pictureNo] != NULL) {
            Model_dtor(self->models[pictureNo], 1);
            self->models[pictureNo] = NULL;
        }
    }
    for (anmNo = 0; anmNo < 14; anmNo++) {
        if (self->anms[anmNo] != NULL) {
            Anm_dtor(self->anms[anmNo], 1);
            self->anms[anmNo] = NULL;
        }
    }
    /* shared parts of the screen */
    if (self->courseModel != NULL) {
        Model_dtor(self->courseModel, 1);
        self->courseModel = NULL;
    }
    if (self->paneSets != NULL) {
        __destroy_new_array(self->paneSets, CTextPaneSet_dtor);
        self->paneSets = NULL;
    }
    if (self->res != NULL) {
        G3dResource_dtor(self->res, 1);
        self->res = NULL;
    }
    if (self->buttonGuide != NULL) {
        CButtonGuide_dtor(self->buttonGuide, 1);
        self->buttonGuide = NULL;
    }
    /* NEW marks */
    for (markNo = 0; markNo < 3; markNo++) {
        if (self->newMarks[markNo] != NULL) {
            CNewMark_dtor(self->newMarks[markNo], 1);
            self->newMarks[markNo] = NULL;
        }
    }
}
