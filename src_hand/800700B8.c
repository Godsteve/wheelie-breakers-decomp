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
