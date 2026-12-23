/* game/race2/race_hud_race_gauge_hud_part4.c  0x80087BA4-0x80087D74. File name and borders are suggestions; see docs/regions/race2.md. */
#include "wb/race2.h"

s32 Anm_GetObj(s32);
M2C_UNK Anm_Restart(s32);
M2C_UNK Anm_SetFrame(s32, f32);
M2C_UNK Model_SetAnim(s32, s32);
void RaceGaugeHud_SetBoostGlow(void *arg0, s32 arg1);
void RaceGaugeHud_SetDCounterCharge(void *arg0, f32 farg0);
void RaceGaugeHud_SetSpeedLevel(void *arg0, s32 arg1);

/* 80087BA4 size 0x6C tested: live test: The caller sets it from racer flag 0x10000. Live, writing 1 to +150 lights the rim of the speed gauge and 0 removes it. | was RaceGaugeHud_SetFlagLamp */
void RaceGaugeHud_SetBoostGlow(void *arg0, s32 arg1) {
    if (arg1 != 0) {
        if ((s32) M2C_FIELD(arg0, s32 *, 0x150) == 0) {
            Anm_Restart(M2C_FIELD(arg0, s32 *, 0xFC));
            Model_SetAnim(M2C_FIELD(arg0, s32 *, 0x7C), Anm_GetObj(M2C_FIELD(arg0, s32 *, 0xFC)));
        }
        M2C_FIELD(arg0, s32 *, 0x150) = 1;
        return;
    }
    M2C_FIELD(arg0, s32 *, 0x150) = 0;
}

/* 80087C10 size 0x90 proven: charge anim frame = 99 * ratio, clamped to 0..99 */
void RaceGaugeHud_SetDCounterCharge(void *arg0, f32 farg0) {
    s32 var_r0;

    var_r0 = (s32) (99.0f * farg0);
    if (var_r0 > 0x63) {
        var_r0 = 0x63;
    } else if (var_r0 < 0) {
        var_r0 = 0;
    }
    Anm_SetFrame(M2C_FIELD(arg0, s32 *, 0xF4), (f32) var_r0);
    Model_SetAnim(M2C_FIELD(arg0, s32 *, 0x74), Anm_GetObj(M2C_FIELD(arg0, s32 *, 0xF4)));
}

/* 80087CA0 size 0xD4 proven: level 0..19 into table 80268710 */
void RaceGaugeHud_SetSpeedLevel(void *arg0, s32 arg1) {
    s32 temp_r5;
    s32 var_r30;

    var_r30 = arg1;
    temp_r5 = M2C_FIELD(arg0, s32 *, 0x88);
    if (temp_r5 != 0) {
        if (arg1 > 0x13) {
            var_r30 = 0x13;
        } else if (arg1 < 0) {
            var_r30 = 0;
        }
        Anm_SetFrame(temp_r5, (f32) var_r30);
        Model_SetAnim(M2C_FIELD(arg0, s32 *, 0x3C), Anm_GetObj(M2C_FIELD(arg0, s32 *, 0x88)));
        Anm_SetFrame(M2C_FIELD(arg0, s32 *, 0x8C), (f32) var_r30);
        Model_SetAnim(M2C_FIELD(arg0, s32 *, 0x3C), Anm_GetObj(M2C_FIELD(arg0, s32 *, 0x8C)));
    }
    M2C_FIELD(arg0, s32 *, 0x15C) = var_r30;
}
