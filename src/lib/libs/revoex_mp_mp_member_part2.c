/* lib/libs/revoex_mp_mp_member_part2.c  0x801F32D8-0x801F3378. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

void MP_ClearMember(void);
extern void *MP_Work;
M2C_UNK memset(void *, M2C_UNK, M2C_UNK);

/* 801F32D8 size 0xA0 likely: member table handling, call structure */
void MP_ClearMember(void) {
    void *temp_r31;

    temp_r31 = MP_Work;
    if (temp_r31 != NULL) {
        M2C_FIELD(temp_r31, s32 *, 0xC7E0) = 0;
        M2C_FIELD(temp_r31, s32 *, 0xC7E4) = 0;
        memset(temp_r31 + 0xC7F2, 0, 0x60);
        memset(temp_r31 + 0xDA40, 0, 0x20);
        memset(temp_r31 + 0xD5C0, 0, 0x400);
        memset(temp_r31 + 0xD9C0, 0, 0x40);
        memset(temp_r31 + 0xDA00, 0, 0x40);
    }
}
