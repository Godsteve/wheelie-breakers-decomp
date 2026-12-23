/* game/menu/race_course_light_glare.c  0x80123C98-0x80123D78. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

void CourseLightGlare_Create(s32 *arg0, s32 arg1);
void *CourseLightGlare_ctor(void *arg0);
s32 *CourseLightGlare_dtor(s32 *arg0, s32 arg1);
void *Model_ctorFile(void *arg0, s32 arg1, s32 arg2);
void *Model_dtor(void *arg0, s32 arg1);
s32 RaceResource_GetLensFlare(void *arg0);
void __dl__FPv(s32 arg0);
s32 operator_new(s32 arg0, s32 arg1);

/* 80123C98 size 0x14 tested: clears, view count 1 | live: one call from Stage_Init per race load; the object goes to Create, Draw and the dtor */
void *CourseLightGlare_ctor(void *arg0) {
    M2C_FIELD(arg0, s32 *, 4) = 1;
    M2C_FIELD(arg0, s32 *, 0) = 0;
    return arg0;
}

/* 80123CAC size 0x6C tested: frees model | live: one call from Stage_dtor when the race is left, object from the ctor, delete flag 1 */
s32 *CourseLightGlare_dtor(s32 *arg0, s32 arg1) {
    s32 temp_r3;

    if (arg0 != NULL) {
        temp_r3 = *arg0;
        if (temp_r3 != 0) {
            Model_dtor((void *) temp_r3, 1);
            *arg0 = 0;
        }
        if (arg1 > 0) {
            __dl__FPv((s32) arg0);
        }
    }
    return arg0;
}

/* 80123D18 size 0x60 tested: model from course archive | live: loads the model that the drawing test showed; with it the lens flare can be drawn */
void CourseLightGlare_Create(s32 *arg0, s32 arg1) {
    s32 temp_r31;
    s32 var_r3;

    temp_r31 = RaceResource_GetLensFlare((void *) arg1);
    var_r3 = operator_new(0x34, 1);
    if (var_r3 != 0) {
        var_r3 = Model_ctorFile((void *) var_r3, temp_r31, 0);
    }
    *arg0 = var_r3;
}
