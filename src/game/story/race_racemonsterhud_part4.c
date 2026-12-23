/* game/story/race_racemonsterhud_part4.c  0x800BC2B4-0x800BC420. File name and borders are suggestions; see docs/regions/story.md. */
#include "wb/story.h"

s32 Anm_GetObj(void *);
M2C_UNK Anm_Restart(void *);
M2C_UNK Anm_SetFrame(void *, s32, f32);
M2C_UNK Model_SetAnim(s32, s32);
void RaceMonsterHud_SetPos(RaceMonsterHud *self, StoryVec3 *pos);
void RaceMonsterHud_SetState(void *arg0, s32 arg1);

/* 800BC2B4 size 0x150 tested: 0 hides the plate, 1-5 show it with one of four anims | live: called 0..5: hidden, plain, Attack ON, leave, Attack ON x2, leave */
void RaceMonsterHud_SetState(void *arg0, s32 arg1) {
    s32 temp_r4;
    void *temp_r3;

    switch (arg1) {                                 /* irregular */
    case 0:
        M2C_FIELD(arg0, s32 *, 0xB0) = 0;
        return;
    case 1:
        M2C_FIELD(arg0, s32 *, 0xB0) = 1;
        temp_r3 = M2C_FIELD(arg0, void **, 0x5C);
        temp_r4 = M2C_FIELD(temp_r3, s32 *, 0x20);
        Anm_SetFrame(temp_r3, temp_r4, (f32) (temp_r4 - 1));
        Model_SetAnim(M2C_FIELD(arg0, s32 *, 0x30), Anm_GetObj(M2C_FIELD(arg0, void **, 0x5C)));
        return;
    case 2:
        M2C_FIELD(arg0, s32 *, 0xB0) = 1;
        Anm_Restart(M2C_FIELD(arg0, void **, 0x58));
        Model_SetAnim(M2C_FIELD(arg0, s32 *, 0x30), Anm_GetObj(M2C_FIELD(arg0, void **, 0x58)));
        return;
    case 3:
        M2C_FIELD(arg0, s32 *, 0xB0) = 1;
        Anm_Restart(M2C_FIELD(arg0, void **, 0x5C));
        Model_SetAnim(M2C_FIELD(arg0, s32 *, 0x30), Anm_GetObj(M2C_FIELD(arg0, void **, 0x5C)));
        return;
    case 4:
        M2C_FIELD(arg0, s32 *, 0xB0) = 1;
        Anm_Restart(M2C_FIELD(arg0, void **, 0x60));
        Model_SetAnim(M2C_FIELD(arg0, s32 *, 0x30), Anm_GetObj(M2C_FIELD(arg0, void **, 0x60)));
        return;
    case 5:
        M2C_FIELD(arg0, s32 *, 0xB0) = 1;
        Anm_Restart(M2C_FIELD(arg0, void **, 0x64));
        Model_SetAnim(M2C_FIELD(arg0, s32 *, 0x30), Anm_GetObj(M2C_FIELD(arg0, void **, 0x64)));
        return;
    }
}

/* 800BC404 size 0x1C tested: vec3 from the monster position (8006EC34) | live: called with other x,z: panel moves there */
/* Sets the place where the display over the monster is drawn. */
void RaceMonsterHud_SetPos(RaceMonsterHud *self, StoryVec3 *pos) {
    f32 x, y, z;

    z = pos->z;
    y = pos->y;
    x = pos->x;
    self->pos.y = y;
    self->pos.x = x;
    self->pos.z = z;
}
