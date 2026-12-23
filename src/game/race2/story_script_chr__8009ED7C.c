/* game/race2/story_script_chr__8009ED7C.c: CScriptChr_SetHighlight. Belongs to game/race2/story_script_chr.c, kept apart because its declarations differ from its neighbours'. */
/* 8009ED7C size 0x150 proven: switches evc_on (2) / evc_off (1) / face (0) anim */
#include "wb/race2.h"

M2C_UNK Anm_GetFrame(s32);
s32 Anm_GetObj(s32);
M2C_UNK Anm_Restart(s32);
M2C_UNK Anm_SetFrame(s32);
M2C_UNK Anm_Stop(s32);
M2C_UNK Model_RemoveAnim(s32, s32);
M2C_UNK Model_SetAnim(s32, s32);

void CScriptChr_SetHighlight(void *arg0, u8 arg1) {
    void *temp_r31;
    void *temp_r31_2;

    if ((arg1 < 3U) && ((u8) M2C_FIELD(arg0, u8 *, 0x3E) != arg1)) {
        if ((s32) M2C_FIELD(arg0, u8 *, 0xA4) != 0) {
            switch ((s32) arg1) {                   /* irregular */
            case 1:
                Model_RemoveAnim(M2C_FIELD(arg0, s32 *, 8), Anm_GetObj(M2C_FIELD(arg0, s32 *, 0xA0)));
                temp_r31 = arg0 + ((arg1 * 4) & 0x3FC);
                Anm_Stop(M2C_FIELD(temp_r31, s32 *, 0x44));
                Anm_Restart(M2C_FIELD(temp_r31, s32 *, 0x44));
                Model_SetAnim(M2C_FIELD(arg0, s32 *, 8), Anm_GetObj(M2C_FIELD(temp_r31, s32 *, 0x44)));
                break;
            case 2:
                Model_RemoveAnim(M2C_FIELD(arg0, s32 *, 8), Anm_GetObj(M2C_FIELD(arg0, s32 *, 0x48)));
                Model_RemoveAnim(M2C_FIELD(arg0, s32 *, 8), Anm_GetObj(M2C_FIELD(arg0, s32 *, 0x4C)));
                Anm_Restart(M2C_FIELD(arg0, s32 *, 0xA0));
                Anm_GetFrame(M2C_FIELD((arg0 + (M2C_FIELD(arg0, u8 *, 0x3D) * 4)), s32 *, 0x50));
                Anm_SetFrame(M2C_FIELD(arg0, s32 *, 0xA0));
                Model_SetAnim(M2C_FIELD(arg0, s32 *, 8), Anm_GetObj(M2C_FIELD(arg0, s32 *, 0xA0)));
                break;
            }
            M2C_FIELD(arg0, u8 *, 0x3E) = arg1;
            return;
        }
        temp_r31_2 = arg0 + ((arg1 * 4) & 0x3FC);
        Anm_Stop(M2C_FIELD(temp_r31_2, s32 *, 0x44));
        Anm_Restart(M2C_FIELD(temp_r31_2, s32 *, 0x44));
        Model_SetAnim(M2C_FIELD(arg0, s32 *, 8), Anm_GetObj(M2C_FIELD(temp_r31_2, s32 *, 0x44)));
        M2C_FIELD(arg0, u8 *, 0x3E) = arg1;
    }
}
