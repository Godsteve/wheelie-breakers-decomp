/* lib/libs/sound_sdy_3d_part2.c  0x801E3D78-0x801E3E10. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

void Sdy_ClearRequest(void *arg0);
void Sdy_Exec10(void *arg0);
s32 Sdy_GetIdNumber(s32 arg0);
void Sdy_Lock(void);
void Sdy_Unlock(void);
void SetPosition__Q34nw4r3snd12Sound3DActorFRCQ34nw4r4math4VEC3(void *arg0, void *arg1);
s32 nw4r_snd_SoundStartable_detail_StartSound(void **arg0, s32 arg1, s32 arg2, s32 arg3);

/* 801E3D78 size 0x98 likely: case 0x10 of execute table */
void Sdy_Exec10(void *arg0) {
    s32 temp_r31;
    s32 temp_r31_2;

    temp_r31 = Sdy_GetIdNumber(M2C_FIELD(arg0, s32 *, 8));
    Sdy_Lock();
    temp_r31_2 = nw4r_snd_SoundStartable_detail_StartSound(M2C_FIELD(arg0, void ***, 0x20), (s32) (arg0 + 0x1C), temp_r31, 0) == 0;
    Sdy_Unlock();
    if (temp_r31_2 == 0) {
        M2C_FIELD(arg0, s8 *, 0xD) = 5;
        Sdy_ClearRequest(arg0);
        return;
    }
    Sdy_Lock();
    SetPosition__Q34nw4r3snd12Sound3DActorFRCQ34nw4r4math4VEC3(M2C_FIELD(arg0, void ***, 0x20), arg0 + 0x24);
    Sdy_Unlock();
    M2C_FIELD(arg0, s8 *, 0xD) = 2;
}
