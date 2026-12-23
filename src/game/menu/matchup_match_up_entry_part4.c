/* game/menu/matchup_match_up_entry_part4.c  0x80112828-0x80112928. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

s32 Anm_GetObj(void *);
M2C_UNK Anm_SetFrame(void *, f32);
void CMatchUpEntry_LeavePlayer(void *arg0, void *arg1);
M2C_UNK Model_RemoveAnim(s32, s32);
M2C_UNK Model_SetAnim(s32, s32);

/* 80112828 size 0x100 proven: frees slot, count -1 */
void CMatchUpEntry_LeavePlayer(void *arg0, void *arg1) {
    void *temp_r31;
    void *temp_r31_2;
    void *temp_r31_3;
    void *temp_r3;
    void *temp_r5;

    temp_r5 = M2C_FIELD(arg1, void **, 0);
    if (temp_r5 != NULL) {
        M2C_FIELD(arg1, s8 *, 0x20) = 0;
        M2C_FIELD(temp_r5, s32 *, 8) = 0;
        M2C_FIELD(temp_r5, s8 *, 0) = 0;
        M2C_FIELD(temp_r5, s8 *, 1) = 0;
        *M2C_FIELD(M2C_FIELD(arg1, void **, 0), s32 **, 0x14) = 0;
        M2C_FIELD(arg0, s32 *, 0x350) = (s32) (M2C_FIELD(arg0, s32 *, 0x350) - 1);
    }
    M2C_FIELD(arg1, void **, 0) = NULL;
    temp_r31 = M2C_FIELD(arg1, void **, 4);
    temp_r3 = M2C_FIELD(M2C_FIELD(temp_r31, void **, 8), void **, 4);
    Anm_SetFrame(temp_r3, (f32) M2C_FIELD(temp_r3, s32 *, 0x20));
    Model_SetAnim(M2C_FIELD(temp_r31, s32 *, 0), Anm_GetObj(M2C_FIELD(M2C_FIELD(temp_r31, void **, 8), void **, 4)));
    temp_r31_2 = M2C_FIELD(arg1, void **, 0x10);
    Anm_SetFrame(*M2C_FIELD(temp_r31_2, void ***, 8), 4.0f);
    Model_SetAnim(M2C_FIELD(temp_r31_2, s32 *, 0), Anm_GetObj(*M2C_FIELD(temp_r31_2, void ***, 8)));
    temp_r31_3 = M2C_FIELD(arg1, void **, 8);
    Model_RemoveAnim(M2C_FIELD(temp_r31_3, s32 *, 0), Anm_GetObj(M2C_FIELD(M2C_FIELD(temp_r31_3, void **, 8), void **, 8)));
}
