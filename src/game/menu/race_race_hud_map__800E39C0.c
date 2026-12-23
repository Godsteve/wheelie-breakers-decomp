/* game/menu/race_race_hud_map__800E39C0.c: CRaceMapHud_SetCourse. Belongs to game/menu/race_race_hud_map.c, kept apart because its declarations differ from its neighbours'. */
/* 800E39C0 size 0x2B4 tested: per course table: map model index, offset, scale, rotation | live: called with 0,1,2,3: four other course shapes on the map, dot moved to another place */
#include "wb/menu.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#pragma use_lmw_stmw off
#include "wb/nw4r_vec3.h"

typedef struct CRaceMapHud {
    /* 0x000 */ void *roadData[4];
    /* 0x010 */ void *numberData[4][2];
    /* 0x030 */ void *res;
    /* 0x034 */ void *mapModels[7];
    /* 0x050 */ void *numberModels[4][2];
    /* 0x070 */ void *roadModels[4];
    /* 0x080 */ void *iconModels[11];  /* 0 to 3 one per racer, 4 to 10 free ones */
    /* 0x0AC */ void *numberAnims[4][2];
    /* 0x0CC */ s32 visible;
    /* 0x0D0 */ s32 ready;
    /* 0x0D4 */ s32 mapIndex;
    /* 0x0D8 */ s32 rotation;  /* quarter turns */
    /* 0x0DC */ f32 mapScale;
    /* 0x0E0 */ VEC3 mapOffset;
    /* 0x0EC */ s32 roads[5];
    /* 0x100 */ void *icons[8];
    /* 0x120 */ VEC3 iconPos[8];
    /* 0x180 */ VEC3 pos;
    /* 0x18C */ VEC3 numberPos[4][2];
    /* 0x1EC */ VEC3 roadPos[4];
    /* 0x21C */ u8 unk21C[0x30];
    /* 0x24C */ VEC3 scale;
} CRaceMapHud;
/* stand-in with the size of the constants that the functions before this one leave in .rodata */
const u8 sEarlierConstants[0xE0] = {1};

extern "C" {
/* Sets the course map for one of 13 courses: which map model to draw, its offset on the screen, the scale from
 * course to map, and the rotation. */
void CRaceMapHud_SetCourse(CRaceMapHud *self, s32 course) {
    /* entries 7 to 12 are the same maps as 1 to 6 */
    s32 mapIndex[13] = {6, 2, 4, 3, 1, 0, 5, 2, 4, 3, 1, 0, 5};
    VEC3 mapOffset[13] = {
        VEC3(9.0f, 0.0f, -22.0f),
        VEC3(-18.0f, 0.0f, -5.0f),
        VEC3(32.0f, 0.0f, 4.0f),
        VEC3(13.0f, 0.0f, -25.0f),
        VEC3(36.0f, 0.0f, -10.0f),
        VEC3(0.0f, 0.0f, 0.0f),
        VEC3(16.0f, 0.0f, -29.0f),
        VEC3(-18.0f, 0.0f, -5.0f),
        VEC3(32.0f, 0.0f, 4.0f),
        VEC3(13.0f, 0.0f, -25.0f),
        VEC3(36.0f, 0.0f, -10.0f),
        VEC3(0.0f, 0.0f, 0.0f),
        VEC3(16.0f, 0.0f, -29.0f),
    };
    f32 mapScale[13] = {0.007f, 0.004f, 0.005f, 0.006f, 0.006f, 0.005f, 0.007f, 0.004f, 0.005f, 0.006f, 0.006f, 0.005f, 0.007f};
    /* quarter turns of the map, see CRaceMapHud_SetIconPos */
    s32 rotation[13] = {1, 3, 0, 0, 0, 0, 0, 3, 0, 0, 0, 0, 0};

    self->mapIndex = mapIndex[course];
    self->mapOffset.x = mapOffset[course].x;
    self->mapOffset.y = mapOffset[course].y;
    self->mapOffset.z = mapOffset[course].z;
    /* squeezed on a wide screen */
    self->mapOffset.x *= self->scale.x;
    self->mapScale = mapScale[course];
    self->rotation = rotation[course];
}
}
#pragma cplusplus reset
