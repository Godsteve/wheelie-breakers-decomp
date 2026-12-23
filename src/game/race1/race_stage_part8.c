/* game/race1/race_stage_part8.c  0x80051EB0-0x80051EC0. File name and borders are suggestions; see docs/regions/race1.md. */
#include "wb/race1.h"

f32 Stage_GetCourseLength(Stage *self);
f32 Stage_GetGoalDistance(Stage *self);

/* 80051EB0 size 0x8 tested: returns +0x2900 | live: 3468.3 = sum of segments; a driven lap was 3484.9 m */
f32 Stage_GetCourseLength(Stage *self) {
    return self->courseLength;
}

/* 80051EB8 size 0x8 likely: returns +0x2908 | live: ran only where expected */
f32 Stage_GetGoalDistance(Stage *self) {
    return self->goalDistance;
}
