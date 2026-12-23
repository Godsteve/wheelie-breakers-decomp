/* game/race2/story_script_chr__8009EECC.c: CScriptChr_SetFace. Belongs to game/race2/story_script_chr.c, kept apart because its declarations differ from its neighbours'. */
/* 8009EECC size 0x168 proven: face frame table chrdata+0C, 0x12 faces */
#include "wb/race2.h"

f32 Anm_GetFrame(s32);
s32 Anm_GetObj(s32);
M2C_UNK Anm_Restart(s32);
M2C_UNK Anm_SetFrame(s32, f32);
M2C_UNK Anm_Stop(s32);
M2C_UNK Model_RemoveAnim(s32, s32);
M2C_UNK Model_SetAnim(s32, s32);

void CScriptChr_SetFace(void *arg0, u8 arg1) {
    f32 temp_f31;
    void *temp_r30;

    if ((arg1 < 0x12U) && (temp_r30 = M2C_FIELD(arg0, void **, 0x40) + arg1, (((u8) M2C_FIELD(temp_r30, u8 *, 0xC) == 0xFF) == 0))) {
        M2C_FIELD(arg0, u8 *, 0x3D) = arg1;
        if ((s32) M2C_FIELD(arg0, u8 *, 0xA4) != 0) {
            temp_f31 = Anm_GetFrame(M2C_FIELD(arg0, s32 *, 0xA0));
            if ((s32) M2C_FIELD(M2C_FIELD(arg0, void **, 0x40), u8 *, 0x68) != 0) {
                Model_RemoveAnim(M2C_FIELD(arg0, s32 *, 8), Anm_GetObj(M2C_FIELD(arg0, s32 *, 0x98)));
                Model_RemoveAnim(M2C_FIELD(arg0, s32 *, 8), Anm_GetObj(M2C_FIELD(arg0, s32 *, 0x9C)));
                Anm_Restart(M2C_FIELD((arg0 + (M2C_FIELD(arg0, u8 *, 0x3D) * 4)), s32 *, 0x50));
                Anm_SetFrame(M2C_FIELD((arg0 + (M2C_FIELD(arg0, u8 *, 0x3D) * 4)), s32 *, 0x50), temp_f31);
                Model_SetAnim(M2C_FIELD(arg0, s32 *, 8), Anm_GetObj(M2C_FIELD((arg0 + (M2C_FIELD(arg0, u8 *, 0x3D) * 4)), s32 *, 0x50)));
                Anm_Restart(M2C_FIELD(arg0, s32 *, 0xA0));
                Anm_SetFrame(M2C_FIELD(arg0, s32 *, 0xA0), temp_f31);
                Model_SetAnim(M2C_FIELD(arg0, s32 *, 8), Anm_GetObj(M2C_FIELD(arg0, s32 *, 0xA0)));
            }
        } else {
            Anm_Stop(M2C_FIELD(arg0, s32 *, 0x44));
            Anm_SetFrame(M2C_FIELD(arg0, s32 *, 0x44), (f32) M2C_FIELD(temp_r30, u8 *, 0xC));
            Model_SetAnim(M2C_FIELD(arg0, s32 *, 8), Anm_GetObj(M2C_FIELD(arg0, s32 *, 0x44)));
        }
    }
}
