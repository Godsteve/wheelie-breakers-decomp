#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)

typedef struct StageModel { void *unk0; void *node; } StageModel;
typedef struct StageAreaView {
    u8 unk0[8];
    StageModel **models;   /* 0x8 */
    u8 unkC[8];
    s32 modelCount;        /* 0x14 */
    u8 unk18[0x24FC];
    u8 areaVisible[0x100]; /* 0x2514 */
} StageAreaView;
extern StageAreaView *gStage;

static inline u8 IsAreaVisible(StageAreaView *stage, void *node) {
    s32 i;

    for (i = 0; i < stage->modelCount; i++) {
        if (node == stage->models[i]->node) {
            return stage->areaVisible[i];
        }
    }
    return 1;
}

/* Tells the scene library whether a part of the course has to be drawn: -1 = leave it out, 0 = draw it. Models
 * that are not part of the course are always drawn. */
s32 Stage_IsAreaVisibleCallback(void *node) {
    if (gStage != NULL && !IsAreaVisible(gStage, node)) {
        return -1;
    }
    return 0;
}
