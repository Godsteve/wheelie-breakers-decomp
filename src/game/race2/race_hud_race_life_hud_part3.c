/* game/race2/race_hud_race_life_hud_part3.c  0x8008930C-0x80089B8C. File name and borders are suggestions; see docs/regions/race2.md. */
#include "wb/race2.h"

void *Anm_GetObj(Anm *anm);
void Anm_SetFrame(Anm *anm, f32 frame);
void Model_SetAnim(void *model, void *anmObj);
void RaceLifeHud_SetDigits(RaceLifeHud *self, s32 value);
void RaceLifeHud_SetState(RaceLifeHud *self, s32 arg1);
void RaceLifeHud_SetValue(RaceLifeHud *self, s32 arg1);
void RaceLifeHud_SetVisible(RaceLifeHud *self, s32 arg1);
void RaceLifeHud_StartChange(RaceLifeHud *self, s32 target, s32 start);

/* 8008930C size 0x178 proven: draws base and digits */
#pragma use_lmw_stmw off
typedef struct Mtx34f {
    f32 m[3][4];
} Mtx34f;
extern void *g_sceneManager;
void *SceneManager_GetLayer(void *self, s32 layer);
void Model_DrawMtx(void *model, void *layer, Mtx34f *mtx, void *scaleVec);
void Mtx34_ctor(Mtx34f *self);
void Mtx34_SetTrans(Mtx34f *self, const Vec3f *trans);
void Mtx34_Scale(Mtx34f *self, const Vec3f *scale);
void Mtx34_dtor(Mtx34f *self, s32 flags);

/* Draws the life point display: background, the digits that are on, and one extra model on top when it is
 * switched on. */
void RaceLifeHud_Draw(RaceLifeHud *self) {
    if (self->visible) {
        /* 0x12 is the scene layer of the race display. */
        void *layer = SceneManager_GetLayer(g_sceneManager, 0x12);
        s32 i;

        if (self->state != 0) {
            Mtx34f mtx;

            Mtx34_ctor(&mtx);
            Mtx34_SetTrans(&mtx, &self->pos);
            Mtx34_Scale(&mtx, &self->scale);
            Model_DrawMtx(self->baseModel, layer, &mtx, 0);
            Mtx34_dtor(&mtx, -1);
        }
        for (i = 0; i < 4; i++) {
            if (self->digitState[i] != 0) {
                Mtx34f mtx;

                Mtx34_ctor(&mtx);
                Mtx34_SetTrans(&mtx, &self->digitPos[i]);
                Mtx34_Scale(&mtx, &self->scale);
                Model_DrawMtx(self->digitModel[i], layer, &mtx, 0);
                Mtx34_dtor(&mtx, -1);
            }
        }
        /* Extra model at the place of the background, with y 0.25 larger. */
        if (self->unkD8 != 0) {
            Mtx34f mtx;
            Vec3f pos;

            Mtx34_ctor(&mtx);
            pos = self->pos;
            pos.y += 0.25f;
            Mtx34_SetTrans(&mtx, &pos);
            Mtx34_Scale(&mtx, &self->scale);
            Model_DrawMtx(self->model30, layer, &mtx, 0);
            Mtx34_dtor(&mtx, -1);
        }
    }
}

/* 80089484 size 0x2C likely: SetState(3) or clears all states | live: not reached */
void RaceLifeHud_SetVisible(RaceLifeHud *self, s32 arg1) {
    if (arg1 != 0) {
        RaceLifeHud_SetState(self, 3);
        return;
    }
    self->state = 0;
    self->digitState[0] = 0;
    self->digitState[1] = 0;
    self->digitState[2] = 0;
    self->digitState[3] = 0;
}

/* 800894B0 size 0xC0 proven: stores target and start value, starts count */
#define RaceLifeHud_SetState ((void (*)(RaceLifeHud *self, s32 state))RaceLifeHud_SetState)
/* Starts counting the life points from start to target. If the display is already open (states 1, 2 and 4), or
 * with 3 or 4 players, it goes on from the number shown now, without the opening. */
void RaceLifeHud_StartChange(RaceLifeHud *self, s32 target, s32 start) {
    if (self->layoutKind != 2 && (self->state == 0 || self->state == 3)) {
        RaceLifeHud_SetState(self, 0);
        self->targetValue = target;
        self->startValue = start;
        self->shownValue = start;
    } else {
        RaceLifeHud_SetState(self, 1);
        self->targetValue = target;
        self->startValue = self->shownValue;
    }
    RaceLifeHud_SetDigits(self, self->startValue);
    /* Flag 0: counting done; 1 to 3: which sounds have been played. */
    self->flag134[0] = 1;
    self->flag134[1] = 0;
    self->flag134[2] = 0;
    self->flag134[3] = 0;
    self->prevFrame = 0.0f;
}
#undef RaceLifeHud_SetState

/* 80089570 size 0x3CC proven: states 0..3 choose anims */
#pragma use_lmw_stmw off
void *Anm_GetObj(Anm *anm);
void Anm_SetFrame(Anm *anm, f32 frame);
void Model_SetAnim(void *model, void *anmObj);
void Anm_Restart(Anm *anm);
void Anm_SetRate(Anm *anm, f32 rate);
void Anm_SetFrame(Anm *anm, f32 frame);

/* Starts one phase of the life point display: 0 opening, 1 counting, 2 ending, 3 shown at once without
 * movement. self->state gets the number plus 1. */
void RaceLifeHud_SetState(RaceLifeHud *self, s32 state) {
    s32 i;
    s32 index;

    switch (state) {
    case 0:
        /* Opening: start the background animations; the counting animation 3 stands still. */
        self->state = 1;
        if (self->anm34[0] != NULL) {
            Anm_Restart(self->anm34[0]);
            Model_SetAnim(self->baseModel, Anm_GetObj(self->anm34[0]));
        }
        Anm_Restart(self->anm34[1]);
        Model_SetAnim(self->baseModel, Anm_GetObj(self->anm34[1]));
        Anm_Restart(self->anm34[3]);
        Anm_SetRate(self->anm34[3], 0.0f);
        Model_SetAnim(self->baseModel, Anm_GetObj(self->anm34[3]));
        for (i = 0; i < 4; i++) {
            self->digitState[i] = 1;
            index = i * 7;
            if (self->digitAnm[0][index] != NULL) {
                Anm_Restart(self->digitAnm[0][index]);
                Model_SetAnim(self->digitModel[i], Anm_GetObj(self->digitAnm[0][index]));
            }
            /* i * 7 + (3 + i): each digit has its own version, animations 3 to 6. */
            index = i * 8 + 3;
            if (self->digitAnm[0][index] != NULL) {
                Anm_Restart(self->digitAnm[0][index]);
                Model_SetAnim(self->digitModel[i], Anm_GetObj(self->digitAnm[0][index]));
            }
        }
        break;
    case 1:
        /* Counting: animation 3 now runs. */
        self->state = 2;
        if (self->anm34[2] != NULL) {
            Anm_Restart(self->anm34[2]);
            Model_SetAnim(self->baseModel, Anm_GetObj(self->anm34[2]));
        }
        Anm_Restart(self->anm34[3]);
        Model_SetAnim(self->baseModel, Anm_GetObj(self->anm34[3]));
        self->digitState[0] = 2;
        self->digitState[1] = 2;
        self->digitState[2] = 2;
        self->digitState[3] = 2;
        break;
    case 2:
        /* Ending. */
        self->state = 3;
        Anm_Restart(self->anm34[4]);
        Model_SetAnim(self->baseModel, Anm_GetObj(self->anm34[4]));
        Anm_Restart(self->anm34[3]);
        Anm_SetRate(self->anm34[3], 0.0f);
        Model_SetAnim(self->baseModel, Anm_GetObj(self->anm34[3]));
        for (i = 0; i < 4; i++) {
            self->digitState[i] = 3;
            /* Animation 1 of each digit. */
            index = i * 7 + 1;
            if (self->digitAnm[0][index] != NULL) {
                Anm_Restart(self->digitAnm[0][index]);
                Model_SetAnim(self->digitModel[i], Anm_GetObj(self->digitAnm[0][index]));
            }
        }
        break;
    case 3:
        /* Shown at once: every opening animation jumps to its last frame. */
        self->state = 4;
        if (self->anm34[0] != NULL) {
            Anm_SetFrame(self->anm34[0], self->anm34[0]->maxFrame - 1);
            Model_SetAnim(self->baseModel, Anm_GetObj(self->anm34[0]));
        }
        Anm_SetFrame(self->anm34[1], self->anm34[1]->maxFrame - 1);
        Model_SetAnim(self->baseModel, Anm_GetObj(self->anm34[1]));
        Anm_Restart(self->anm34[3]);
        Anm_SetRate(self->anm34[3], 0.0f);
        Model_SetAnim(self->baseModel, Anm_GetObj(self->anm34[3]));
        for (i = 0; i < 4; i++) {
            self->digitState[i] = 4;
            index = i * 7;
            if (self->digitAnm[0][index] != NULL) {
                Anm_SetFrame(self->digitAnm[0][index], self->digitAnm[0][index]->maxFrame - 1);
                Model_SetAnim(self->digitModel[i], Anm_GetObj(self->digitAnm[0][index]));
            }
            index = i * 8 + 3;
            if (self->digitAnm[0][index] != NULL) {
                Anm_SetFrame(self->digitAnm[0][index], self->digitAnm[0][index]->maxFrame - 1);
                Model_SetAnim(self->digitModel[i], Anm_GetObj(self->digitAnm[0][index]));
            }
        }
        break;
    }
}

/* 8008993C size 0x14 proven: clamps to 0, stores +130, calls SetDigits */
#define RaceLifeHud_SetDigits ((void (*)(RaceLifeHud *self, s32 arg1))RaceLifeHud_SetDigits)
void RaceLifeHud_SetValue(RaceLifeHud *self, s32 arg1) {
    s32 var_r4;

    var_r4 = arg1;
    if (var_r4 < 0) {
        var_r4 = 0;
    }
    self->shownValue = var_r4;
    RaceLifeHud_SetDigits(self, var_r4);
}
#undef RaceLifeHud_SetDigits

/* 80089950 size 0x23C proven: splits value in 4 digits */
/* shows a number of up to four digits; leading digits that are not used get the blank frame 10 */
void RaceLifeHud_SetDigits(RaceLifeHud *self, s32 value) {
    s32 digit;

    if (value < 0) {
        value = 0;
    }
    digit = 0;
    if (value >= 1000) {
        Anm_SetFrame(self->digitAnm[digit][2], value % 10000 / 1000);
    } else {
        Anm_SetFrame(self->digitAnm[digit][2], 10.0f);
    }
    Model_SetAnim(self->digitModel[digit], Anm_GetObj(self->digitAnm[digit][2]));
    digit = 1;
    if (value >= 100) {
        Anm_SetFrame(self->digitAnm[digit][2], value % 1000 / 100);
    } else {
        Anm_SetFrame(self->digitAnm[digit][2], 10.0f);
    }
    Model_SetAnim(self->digitModel[digit], Anm_GetObj(self->digitAnm[digit][2]));
    digit = 2;
    if (value >= 10) {
        Anm_SetFrame(self->digitAnm[digit][2], value % 100 / 10);
    } else {
        Anm_SetFrame(self->digitAnm[digit][2], 10.0f);
    }
    Model_SetAnim(self->digitModel[digit], Anm_GetObj(self->digitAnm[digit][2]));
    digit = 3;
    Anm_SetFrame(self->digitAnm[digit][2], value % 10);
    Model_SetAnim(self->digitModel[digit], Anm_GetObj(self->digitAnm[digit][2]));
}
