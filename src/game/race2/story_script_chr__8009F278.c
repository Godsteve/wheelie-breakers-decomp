/* game/race2/story_script_chr__8009F278.c: CScriptChr_StartIdleAnm. Belongs to game/race2/story_script_chr.c, kept apart because its declarations differ from its neighbours'. */
/* 8009F278 size 0xE0 proven: changes ev_Indin for face + ev_Indwait anims */
#include "wb/race2.h"

s32 Anm_GetObj(s32);
M2C_UNK Anm_Restart(s32);
M2C_UNK Anm_SetFrame(s32, f32);
M2C_UNK Model_RemoveAnim(s32, s32);
M2C_UNK Model_SetAnim(s32, s32);

void CScriptChr_StartIdleAnm(void *arg0, f32 farg0) {
    if ((s32) M2C_FIELD(M2C_FIELD(arg0, void **, 0x40), u8 *, 0x68) != 0) {
        Model_RemoveAnim(M2C_FIELD(arg0, s32 *, 8), Anm_GetObj(M2C_FIELD(arg0, s32 *, 0x98)));
        Model_RemoveAnim(M2C_FIELD(arg0, s32 *, 8), Anm_GetObj(M2C_FIELD(arg0, s32 *, 0x9C)));
        Anm_Restart(M2C_FIELD((arg0 + (M2C_FIELD(arg0, u8 *, 0x3D) * 4)), s32 *, 0x50));
        Anm_SetFrame(M2C_FIELD((arg0 + (M2C_FIELD(arg0, u8 *, 0x3D) * 4)), s32 *, 0x50), farg0);
        Model_SetAnim(M2C_FIELD(arg0, s32 *, 8), Anm_GetObj(M2C_FIELD((arg0 + (M2C_FIELD(arg0, u8 *, 0x3D) * 4)), s32 *, 0x50)));
        Anm_Restart(M2C_FIELD(arg0, s32 *, 0xA0));
        Anm_SetFrame(M2C_FIELD(arg0, s32 *, 0xA0), farg0);
        Model_SetAnim(M2C_FIELD(arg0, s32 *, 8), Anm_GetObj(M2C_FIELD(arg0, s32 *, 0xA0)));
    }
}
