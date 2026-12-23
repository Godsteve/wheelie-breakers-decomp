/* game/race1/race_stage_path_2.c  0x80070034-0x80070180. File name and borders are suggestions; see docs/regions/race1.md. */
#include "wb/race1.h"

void *StagePathCurve_dtor(StagePathCurve *self, s32 mode);
StagePath *StagePath_ctor(StagePath *self);
void *StagePath_dtor(StagePath *self, s32 mode);
void __destroy_new_array(void *block, void *dtor);
void __dl__FPv(s32 arg0);

/* 80070034 size 0x14 likely: clears three words | live: ran only where expected */
StagePath *StagePath_ctor(StagePath *self) {
    self->file = NULL;
    self->header = NULL;
    self->curves = NULL;
    return self;
}

/* 80070048 size 0x70 likely: deletes the curve array | live: ran only where expected */
/* Destructor of the course path. Frees the curves; with mode above 0 the object itself too. */
void *StagePath_dtor(StagePath *self, s32 mode) {
    if (self != NULL) {
        if (self->curves != NULL) {
            __destroy_new_array(self->curves, StagePathCurve_dtor);
            self->curves = NULL;
        }
        if (mode > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}

/* 800700B8 size 0xC8 proven: builds one curve object per path of a .pth file */
void *operator_new_array(u32 size, s32 heap);
void *__construct_new_array(void *block, void *ctor, void *dtor, u32 size, u32 count);
void *StagePathCurve_ctor(StagePathCurve *self);
void *StagePathCurve_dtor(StagePathCurve *self, s32 mode);

/* head of a .pth file; the curves follow, each a point count and its points */
typedef struct StagePathHeader {
    s32 unk0;
    s32 curveCount; /* 0x4 */
} StagePathHeader; /* size 0x8 */

/* Sets up the course path from a loaded .pth file. */
void StagePath_Init(StagePath *self, StagePathHeader *file) {
    s32 count;
    /* The curve data starts right after the header. */
    u8 *data = (u8 *)(file + 1);
    s32 i;

    self->file = file;
    self->header = file;
    count = file->curveCount;
    self->curves = __construct_new_array(operator_new_array(count * sizeof(StagePathCurve) + 0x10, 1), StagePathCurve_ctor, StagePathCurve_dtor, sizeof(StagePathCurve), count);
    for (i = 0; i < ((StagePathHeader *)self->header)->curveCount; i++) {
        /* Each curve is a point count followed by its points. */
        self->curves[i].pointCount = (s32 *)data;
        data += sizeof(s32);
        self->curves[i].points = (RaceVec3 *)data;
        data += *self->curves[i].pointCount * sizeof(RaceVec3);
    }
}
