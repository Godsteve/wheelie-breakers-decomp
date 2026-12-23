/* game/race2/race_hud_race_result_hud__80090250.c: RaceResultHud_SetEntry. Belongs to game/race2/race_hud_race_result_hud.c, kept apart because its declarations differ from its neighbours'. */
/* 80090250 size 0x418 proven: formats %01d'%02d''%02d time and %02dpts */
#include "wb/race2.h"

#pragma use_lmw_stmw off
/* RaceResultHud with the row and button animations as arrays */
typedef struct ResultRow {
    u8 used; /* 0x0 */
    s8 anmState; /* 0x1 0 in, 1 waiting, 2 out */
    s8 racer; /* 0x2 */
    s8 iconFrame; /* 0x3 */
    s8 rank; /* 0x4 */
    s8 plate; /* 0x5 which of the two row plates */
    s8 rowAnm; /* 0x6 */
    s8 unk7; /* 0x7 */
    s32 unk8; /* 0x8 */
    f32 time; /* 0xC */
    f32 points; /* 0x10 */
    f32 addPoints; /* 0x14 */
    char timeText[0x20]; /* 0x18 */
    char pointsText[0x20]; /* 0x38 */
    char totalText[0x20]; /* 0x58 */
    const char *text; /* 0x78 */
    void *name; /* 0x7C */
} ResultRow; /* size 0x80 */
typedef struct ResultHud {
    void *file0[3]; /* 0x0 */
    void *fileC[4]; /* 0xC */
    void *file1C[2][8]; /* 0x1C */
    void *unk5C; /* 0x5C */
    void *titleModel[3]; /* 0x60 */
    void *rowModel[2][8]; /* 0x6C */
    void *modelAC[3]; /* 0xAC */
    void *buttonModel[4]; /* 0xB8 */
    void *rewardModel; /* 0xC8 */
    Anm *rowAnm[2][8][8]; /* 0xCC plate, row, animation */
    Anm *anm2CC; /* 0x2CC */
    Anm *buttonAnm[4][6]; /* 0x2D0 */
    void *rowBlend[2][8]; /* 0x330 */
    ResultRow rows[8]; /* 0x370 */
    s32 state; /* 0x770 */
    s32 nextState; /* 0x774 */
    s32 menuOpen; /* 0x778 */
    s32 menuResult; /* 0x77C -1 at open, then what the chosen button does */
    s32 mode; /* 0x780 1 GP, 2 no ranking */
    s32 visible; /* 0x784 */
    s32 cursor; /* 0x788 */
    s32 buttonCount; /* 0x78C */
    s32 rowCount; /* 0x790 */
    s32 hasReward; /* 0x794 */
    Vec3f titlePos; /* 0x798 */
    Vec3f rowPos[8]; /* 0x7A4 */
    Vec3f pos804; /* 0x804 */
    Vec3f pos810; /* 0x810 */
    Vec3f buttonPos[4]; /* 0x81C */
    Vec3f scale; /* 0x84C */
    const char *text858; /* 0x858 */
    const char *text85C; /* 0x85C */
    const char *text860; /* 0x860 */
    void *racerNames[8]; /* 0x864 */
    void *unk884[8]; /* 0x884 */
    void *helpText[4]; /* 0x8A4 */
    void *buttonText[4]; /* 0x8B4 */
    void *rewardLabel[10]; /* 0x8C4 */
    void *unitText; /* 0x8EC */
    char rewardText[9][0x10]; /* 0x8F0 */
    void *rowLayout[8]; /* 0x980 */
    void *layout9A0; /* 0x9A0 */
    void *buttonLayout[4]; /* 0x9A4 */
    void *layout9B4; /* 0x9B4 */
} ResultHud; /* size 0x9B8 */
#define TIME_LIMIT 360000.0f /* 100 hours in frames of 1/60 s */
extern const char lbl_80250FB0[3][16]; /* "%01d'%02d''%02d", "---'---''---", "%02dpts" */
s32 sprintf(char *dst, const char *format, ...);
f64 floor(f64 x);
void Anm_SetFrame(Anm *anm, f32 frame);
void Anm_Restart(Anm *anm);
void *Anm_GetObj(Anm *anm);
void Model_SetAnim(void *model, void *anmObj);

/* fills one row of the ranking; kind 1 to 3 show a text instead of the time */
void RaceResultHud_SetEntry(ResultHud *self, s32 row, s32 racer, s32 rank, s32 kind, s32 rowAnm, s32 plate, s32 unk7, f32 time, f32 points, f32 addPoints) {
    s32 iconFrame[16] = {45, 0, 3, 15, 6, 9, 12, 21, 24, 27, 30, 33, 18, 36, 39, 42};

    self->rows[row].used = 1;
    self->rows[row].racer = racer;
    self->rows[row].iconFrame = iconFrame[racer];
    self->rows[row].rank = rank;
    self->rows[row].plate = plate;
    self->rows[row].rowAnm = rowAnm;
    self->rows[row].unk7 = unk7;
    self->rows[row].time = time;
    self->rows[row].points = points;
    self->rows[row].addPoints = addPoints;
    self->rows[row].name = self->racerNames[racer];
    Anm_SetFrame(self->rowAnm[plate][row][1], rank);
    Anm_SetFrame(self->rowAnm[plate][row][7], unk7 + self->rows[row].iconFrame);
    Anm_Restart(self->rowAnm[plate][0][rowAnm + row * 8 + 2]);
    Model_SetAnim(self->rowModel[plate][row], Anm_GetObj(self->rowAnm[plate][0][rowAnm + row * 8 + 2]));
    switch (kind) {
    case 1:
        sprintf(self->rows[row].timeText, self->text858);
        break;
    case 2:
        sprintf(self->rows[row].timeText, self->text85C);
        break;
    case 3:
        sprintf(self->rows[row].timeText, self->text860);
        break;
    default:
        if (time > 0.0f) {
            s32 minutes;
            s32 seconds;
            s32 hundredths;

            if (time > TIME_LIMIT) {
                time = TIME_LIMIT;
            } else if (time < 0.0f) {
                time = 0.0f;
            }
            if (time < TIME_LIMIT) {
                minutes = (f32) floor(time / 3600.0f);
                time -= 3600.0f * minutes;
                seconds = (f32) floor(time / 60.0f);
                time -= 60.0f * seconds;
                hundredths = (f32) floor(100.0f * (time / 60.0f));
            } else {
                minutes = 99;
                seconds = 59;
                hundredths = 99;
            }
            sprintf(self->rows[row].timeText, lbl_80250FB0[0], minutes, seconds, hundredths);
        } else {
            sprintf(self->rows[row].timeText, lbl_80250FB0[1]);
        }
        break;
    }
    sprintf(self->rows[row].pointsText, lbl_80250FB0[2], (s32) (f32) floor(0.5f + points));
    sprintf(self->rows[row].totalText, lbl_80250FB0[2], (s32) (f32) floor(0.5f + (points + addPoints)));
}
