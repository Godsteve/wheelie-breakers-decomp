/* game/race1/race_race_camera_base__80071F84.c: CRaceCameraBase_UpdateStageArea. Belongs to game/race1/race_race_camera_base.c, kept apart because its declarations differ from its neighbours'. */
/* 80071F84 size 0x138 tested: calls Stage_UpdateVisibleAreas with camera or racer line | live: off: area number stays 1 while the real one becomes 2 */
#include "wb/race1.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/vec_r3d.h"
extern "C" {
struct CameraTarget {
    u8 unk0[0x42C];
    VEC3 pos; /* 0x42C */
};
struct CameraView {
    u8 unk0[0x4];
    Stage *stage; /* 0x04 */
    CameraTarget *racer; /* 0x08 */
    VEC3 pos; /* 0x0C */
    VEC3 target; /* 0x18 */
    u8 unk24[0x18];
    s32 areaNo; /* 0x3C */
    f32 coursePos; /* 0x40 */
    s16 backward; /* 0x44, looks against the course direction */
    u8 useRacerForArea; /* 0x46 */
};
void Stage_UpdateVisibleAreas(Stage *self, s32 *areaNo, f32 *coursePos, s16 *backward, VEC3 pos, VEC3 target);
static inline VEC3 GetPos(const CameraTarget *racer) {
    return racer->pos;
}

/* tells the stage which part of the course is seen, from the camera or from the racer it follows */
void CRaceCameraBase_UpdateStageArea(CameraView *self) {
    VEC3 pos;
    VEC3 target;

    if (self->useRacerForArea) {
        pos = GetPos(self->racer);
        target = (self->target - self->pos) + pos;
    } else {
        pos = self->pos;
        target = self->target;
    }
    Stage_UpdateVisibleAreas(self->stage, &self->areaNo, &self->coursePos, &self->backward, pos, target);
}
}
#pragma cplusplus reset
