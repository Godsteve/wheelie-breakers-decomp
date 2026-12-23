/* game/engine/system_model_part2.c  0x80024F2C-0x80024FF0. File name and borders are suggestions; see docs/regions/engine.md. */
#include "wb/engine.h"

s32 GetResNodeNumEntries__Q34nw4r3g3d6ResMdlCFv(void **arg0);
s32 GetResNode__Q34nw4r3g3d6ResMdlCFPCc(void **arg0);
void *GetResNode__Q34nw4r3g3d6ResMdlCFUl(void **arg0, s32 arg1);
s32 Model_FindNode(Model *self, s32 arg1, s32 *arg2);
s32 Model_GetNodeCount(Model *self);
s32 Model_GetResNode(Model *self, s32 arg1, s32 *arg2);

/* 80024F2C size 0x1C likely: ResMdl query at 8021D3D4, 0 without a model | live: ran only where expected */
s32 Model_GetNodeCount(Model *self) {
    if ((void *) self->scnMdl != NULL) {
        return GetResNodeNumEntries__Q34nw4r3g3d6ResMdlCFv(&self->resMdl);
    }
    return 0;
}

/* 80024F48 size 0x54 proven: ResMdl lookup by name, returns success */
s32 Model_FindNode(Model *self, s32 arg1, s32 *arg2) {
    s32 temp_r3;

    if ((void *) self->scnMdl != NULL) {
        temp_r3 = GetResNode__Q34nw4r3g3d6ResMdlCFPCc(&self->resMdl);
        *arg2 = temp_r3;
        if (temp_r3 != 0) {
            return 1;
        }
    }
    return 0;
}

/* 80024F9C size 0x54 proven: ResNode by index */
s32 Model_GetResNode(Model *self, s32 arg1, s32 *arg2) {
    s32 temp_r3;

    if ((void *) self->scnMdl != NULL) {
        temp_r3 = GetResNode__Q34nw4r3g3d6ResMdlCFUl(&self->resMdl, arg1);
        *arg2 = temp_r3;
        if (temp_r3 != 0) {
            return 1;
        }
    }
    return 0;
}
