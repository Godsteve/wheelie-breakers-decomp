/* game/race2/race_hud_race_result_hud__80090BE4.c: RaceResultHud_SortByTotalPoints. Belongs to game/race2/race_hud_race_result_hud.c, kept apart because its declarations differ from its neighbours'. */
/* 80090BE4 size 0x11E0 proven: sorts rows by total points (GP) */
#include "wb/race2.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma inline_depth(8)
extern "C" {
/* RaceResultHud with the row and button animations as arrays */
struct ResultRow {
    u8 used; /* 0x0 */
    s8 anmState; /* 0x1 0 in, 1 waiting, 2 out */
    s8 racer; /* 0x2 */
    s8 iconFrame; /* 0x3 */
    s8 rank; /* 0x4 */
    s8 plate; /* 0x5 which of the two row plates */
    s8 rowAnm; /* 0x6 */
    s8 unk7; /* 0x7 */
    s8 unk8; /* 0x8 */
    f32 time; /* 0xC */
    f32 points; /* 0x10 */
    f32 addPoints; /* 0x14 */
    char timeText[0x20]; /* 0x18 */
    char pointsText[0x20]; /* 0x38 */
    char totalText[0x20]; /* 0x58 */
    const char *text; /* 0x78 */
    void *name; /* 0x7C */
    ResultRow() {}
}; /* size 0x80 */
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
    Anm *rowAnm[2][64]; /* 0xCC plate, row * 8 + animation */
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
void RaceResultHud_SetEntry(ResultHud *self, s32 row, s32 racer, s32 rank, s32 kind, s32 rowAnm, s32 plate, s32 unk7, f32 time, f32 points, f32 addPoints);

/* sorts the used rows by the sum of points and numbers them; equal sums share a rank */
void RaceResultHud_SortByTotalPoints(ResultHud *self) {
    ResultRow rows[8];
    s32 count = 0;
    s32 i, j;

    for (i = 0; i < 8; i++) {
        if (self->rows[i].used) {
            rows[count] = self->rows[i];
            count++;
        }
        self->rows[i].used = 0;
    }
    for (i = 0; i < count - 1; i++) {
        for (j = i + 1; j < count; j++) {
            if ((rows[i].points + rows[i].addPoints) < (rows[j].points + rows[j].addPoints)) {
                ResultRow row = rows[i];

                rows[i] = rows[j];
                rows[j] = row;
            }
        }
    }
    rows[0].rank = 0;
    for (i = 1; i < count; i++) {
        if ((rows[i].points + rows[i].addPoints) >= (rows[i - 1].points + rows[i - 1].addPoints)) {
            rows[i].rank = rows[i - 1].rank;
        } else {
            rows[i].rank = i;
        }
    }
    for (i = 0; i < count; i++) {
        RaceResultHud_SetEntry(self, i, rows[i].racer, rows[i].rank, 0, rows[i].rowAnm, rows[i].plate, rows[i].unk7, rows[i].time, rows[i].points, rows[i].addPoints);
        self->rows[i].name = rows[i].name;
    }
}
}
#pragma cplusplus reset
