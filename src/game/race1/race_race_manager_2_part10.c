/* game/race1/race_race_manager_2_part10.c  0x80047794-0x800478D0. File name and borders are suggestions; see docs/regions/race1.md. */
#include "wb/race1.h"

void Model_RemoveAnim(void *model, void *anmObj);
void *Motion_GetAnmObj(void *self);
void *Motion_ctorResByName(void *self, G3dResource *resource, void *model, const char *name, s32 heap);
void *Motion_dtor(void *self, s32 destroy);
void RaceManager_SetIntroRiderAnim(RaceManager *self, s16 riderId);
void __dl__FPv(s32 arg0);
s32 dtor_80047794(s32 arg0, s32 arg1);
void *operator_new(u32 size, s32 heap);
extern char sIntroRiderAnimNames[7][128];

/* 80047794 size 0x40 guess: only deletes itself when the flag is positive; used by exception tables only | live: not reached */
s32 dtor_80047794(s32 arg0, s32 arg1) {
    if ((arg0 != 0) && (arg1 > 0)) {
        __dl__FPv(arg0);
    }
    return arg0;
}

/* 800477D4 size 0xFC tested: chooses a w99_c01_Player animation for a rider | live: off: rider in another pose in the VS intro */
/* Gives the intro model the animation that fits a character. Six characters have their own, all others use
 * number 0. */
void RaceManager_SetIntroRiderAnim(RaceManager *self, s16 riderId) {
    s32 anim;
    void *motion;

    if (self->introAnim != NULL) {
        /* Take the old animation off the model and delete it. */
        Model_RemoveAnim(self->introModel, Motion_GetAnmObj(self->introAnim));
        if (self->introAnim != NULL) {
            Motion_dtor(self->introAnim, 1);
            self->introAnim = NULL;
        }
    }
    anim = 0;
    /* Character numbers: 4 Aki, 5 Lua, 6 Luka, 12 Yeager, 9 Takasu, 11 Jill. */
    switch (riderId) {
    case 4:
        anim = 1;
        break;
    case 5:
        anim = 2;
        break;
    case 6:
        anim = 3;
        break;
    case 12:
        anim = 4;
        break;
    case 9:
        anim = 5;
        break;
    case 11:
        anim = 6;
        break;
    }
    motion = operator_new(0x14, 1);
    if (motion != NULL) {
        motion = Motion_ctorResByName(motion, self->resource58, self->introModel, sIntroRiderAnimNames[anim], 1);
    }
    self->introAnim = motion;
}
