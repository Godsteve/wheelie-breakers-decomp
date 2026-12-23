/* game/race1/system_font_mgr.c  0x80073814-0x800738C8. File name and borders are suggestions; see docs/regions/race1.md. */
#include "wb/race1.h"

void FontMgr_Create(void);
s32 FontMgr_ctor(void *arg0);
extern s32 gFontMgr;
s32 operator_new(s32 arg0, s32 arg1);

/* 80073814 size 0x6C likely: clears font and texture lists | live: ran only where expected */
s32 FontMgr_ctor(void *arg0) {
    gFontMgr = 0;
    M2C_FIELD(arg0, s32 *, 0x4380C) = 0;
    M2C_FIELD(arg0, s32 *, 0x43810) = 0;
    M2C_FIELD(arg0, s32 *, 0x43814) = 0;
    M2C_FIELD(arg0, s32 *, 0x43818) = 0;
    M2C_FIELD(arg0, s32 *, 0x43830) = 0;
    M2C_FIELD(arg0, s32 *, 0x43834) = 0;
    M2C_FIELD(arg0, s32 *, 0x43838) = 0;
    M2C_FIELD(arg0, s32 *, 0x4383C) = 0;
    M2C_FIELD(arg0, s32 *, 0x43844) = 0;
    M2C_FIELD(arg0, s32 *, 0x43848) = 0;
    M2C_FIELD(arg0, s32 *, 0x4384C) = 0;
    M2C_FIELD(arg0, s32 *, 0x43850) = 0;
    M2C_FIELD(arg0, s32 *, 0x43858) = 0;
    M2C_FIELD(arg0, s32 *, 0x4385C) = 0;
    M2C_FIELD(arg0, s32 *, 0x43860) = 0;
    M2C_FIELD(arg0, s32 *, 0x43864) = 0;
    M2C_FIELD(arg0, s8 *, 0x4381C) = 0;
    M2C_FIELD(arg0, s8 *, 0x43840) = 0;
    M2C_FIELD(arg0, s8 *, 0x43854) = 0;
    M2C_FIELD(arg0, s8 *, 0x43868) = 0;
    M2C_FIELD(arg0, s8 *, 0x43808) = 1;
    M2C_FIELD(arg0, s32 *, 0) = 0;
    return (s32) arg0;
}

/* 80073880 size 0x48 likely: allocates 0x43B3C bytes and stores gFontMgr | live: ran only where expected */
void FontMgr_Create(void) {
    s32 var_r3;

    if ((s32) gFontMgr == 0) {
        var_r3 = operator_new(0x43B3C, 0);
        if (var_r3 != 0) {
            var_r3 = FontMgr_ctor((void *) var_r3);
        }
        gFontMgr = var_r3;
    }
}
