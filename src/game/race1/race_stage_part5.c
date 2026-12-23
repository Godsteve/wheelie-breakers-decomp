/* game/race1/race_stage_part5.c  0x80050C5C-0x80050C8C. File name and borders are suggestions; see docs/regions/race1.md. */
#include "wb/race1.h"

void CourseLightGlare_Draw(void *arg0);
s32 HitGroup_CheckRay(HitGroup *self, HitRay *ray, s32 a);
s32 Stage_CheckHit(Stage *self, HitRay *ray);
void Stage_DrawLensFlare(Stage *self);

/* 80050C5C size 0x24 tested: forwards to lens flare object +0x2918 | live: sun.s01 with byte +0x2920=1: 61 calls of CourseLightGlare_Draw; off: 0 */
void Stage_DrawLensFlare(Stage *self) {
    if (((s32) self->unk2920[0] != 0) && !(self->flags & 0x400)) {
        CourseLightGlare_Draw(self->lensFlare);
    }
}

/* 80050C80 size 0xC likely: forwards to HitGroup_Check | live: ran only where expected */
/* Tests a ray against the course. The hit is stored in ray; the return value says whether something was hit. */
s32 Stage_CheckHit(Stage *self, HitRay *ray) {
    return HitGroup_CheckRay(self->hitGroup, ray, 0);
}
